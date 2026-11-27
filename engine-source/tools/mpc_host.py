"""Minimal VST2 host in Python (ctypes) that talks to an MPC plugin .so the way
the MPC does: VSTPluginMain, effOpen, sample rate / block size, resume,
setParameter / getParameter, effProcessEvents and processReplacing. It records
every audioMasterAutomate the plugin sends. Used by the pick-list, pitch-bend
and mod-wheel tests. AC3 Technologies."""
import ctypes as C
import math
import os

PTR = C.c_void_p
INTPTR = C.c_ssize_t
HostCB = C.CFUNCTYPE(INTPTR, PTR, C.c_int32, C.c_int32, INTPTR, PTR, C.c_float)


class AEffect(C.Structure):
    pass


Dispatcher = C.CFUNCTYPE(INTPTR, C.POINTER(AEffect), C.c_int32, C.c_int32, INTPTR, PTR, C.c_float)
Process = C.CFUNCTYPE(None, C.POINTER(AEffect), C.POINTER(C.POINTER(C.c_float)), C.POINTER(C.POINTER(C.c_float)), C.c_int32)
SetParam = C.CFUNCTYPE(None, C.POINTER(AEffect), C.c_int32, C.c_float)
GetParam = C.CFUNCTYPE(C.c_float, C.POINTER(AEffect), C.c_int32)
AEffect._fields_ = [("magic", C.c_int32), ("dispatcher", Dispatcher), ("process", PTR),
                    ("setParameter", SetParam), ("getParameter", GetParam),
                    ("numPrograms", C.c_int32), ("numParams", C.c_int32), ("numInputs", C.c_int32),
                    ("numOutputs", C.c_int32), ("flags", C.c_int32), ("resvd1", INTPTR), ("resvd2", INTPTR),
                    ("initialDelay", C.c_int32), ("realQualities", C.c_int32), ("offQualities", C.c_int32),
                    ("ioRatio", C.c_float), ("object", PTR), ("user", PTR), ("uniqueID", C.c_int32),
                    ("version", C.c_int32), ("processReplacing", Process), ("processDoubleReplacing", PTR),
                    ("future", C.c_char * 56)]


class VstMidiEvent(C.Structure):
    _fields_ = [("type", C.c_int32), ("byteSize", C.c_int32), ("deltaFrames", C.c_int32), ("flags", C.c_int32),
                ("noteLength", C.c_int32), ("noteOffset", C.c_int32), ("midiData", C.c_uint8 * 4),
                ("detune", C.c_int8), ("noteOffVelocity", C.c_int8), ("reserved1", C.c_int8), ("reserved2", C.c_int8)]


def _events_type(n):
    class VstEventsN(C.Structure):
        _fields_ = [("numEvents", C.c_int32), ("reserved", INTPTR), ("events", PTR * max(2, n))]
    return VstEventsN


effOpen, effSetProgram, effGetProgram, effGetParamDisplay, effGetParamName = 0, 2, 3, 7, 8
effSetSampleRate, effSetBlockSize, effMainsChanged, effGetChunk, effSetChunk = 10, 11, 12, 23, 24
effProcessEvents, effCanDo, effGetParameterProperties = 25, 51, 56


class Host:
    def __init__(self, so, sr=44100.0, block=512, echo=True):
        # echo: like the MPC, answer an audioMasterAutomate by calling
        # setParameter with the same value from inside the callback.
        self.lib = C.CDLL(os.path.abspath(so))
        self.echo = echo
        self.automates = []
        self.calls = []

        def cb(eff, opcode, index, value, ptr, opt):
            self.calls.append(opcode)
            if opcode == 1:            # audioMasterVersion
                return 2400
            if opcode == 0:            # audioMasterAutomate
                self.automates.append((index, opt))
                if self.echo and getattr(self, "a", None) is not None:
                    self.a.setParameter(self.e, index, opt)
                return 0
            return 0                   # GetTime: no transport; everything else: unsupported
        self._cb = HostCB(cb)
        main = self.lib.VSTPluginMain
        main.restype = C.POINTER(AEffect)
        main.argtypes = [HostCB]
        self.e = main(self._cb)
        if not self.e:
            raise RuntimeError("VSTPluginMain returned NULL")
        self.a = self.e.contents
        self.sr, self.block = sr, block
        self.disp(effOpen)
        self.disp(effSetSampleRate, opt=sr)
        self.disp(effSetBlockSize, value=block)
        self.disp(effMainsChanged, value=1)
        n = max(2, self.a.numOutputs)
        self._bufs = [(C.c_float * block)() for _ in range(n)]
        self._outs = (C.POINTER(C.c_float) * n)(*[C.cast(b, C.POINTER(C.c_float)) for b in self._bufs])
        self._ins = (C.POINTER(C.c_float) * max(1, self.a.numInputs))()
        self._inbufs = [(C.c_float * block)() for _ in range(max(1, self.a.numInputs))]
        for i, b in enumerate(self._inbufs):
            self._ins[i] = C.cast(b, C.POINTER(C.c_float))

    def disp(self, op, index=0, value=0, ptr=None, opt=0.0):
        return self.a.dispatcher(self.e, op, index, value, ptr, opt)

    def num_params(self):
        return self.a.numParams

    def set(self, i, norm):
        self.a.setParameter(self.e, i, float(norm))

    def get(self, i):
        return self.a.getParameter(self.e, i)

    def name(self, i):
        b = C.create_string_buffer(256)
        self.disp(effGetParamName, i, 0, C.cast(b, PTR))
        return b.value.decode("utf-8", "replace")

    def display(self, i):
        b = C.create_string_buffer(256)
        self.disp(effGetParamDisplay, i, 0, C.cast(b, PTR))
        return b.value.decode("utf-8", "replace")

    def midi(self, events):
        """events: [(delta, b0, b1, b2)]"""
        if not events:
            return
        evs = []
        for d, b0, b1, b2 in events:
            m = VstMidiEvent()
            m.type, m.byteSize, m.deltaFrames = 1, C.sizeof(VstMidiEvent), d
            m.midiData[0], m.midiData[1], m.midiData[2] = b0, b1, b2
            evs.append(m)
        T = _events_type(len(evs))
        ve = T()
        ve.numEvents = len(evs)
        for k, m in enumerate(evs):
            ve.events[k] = C.cast(C.pointer(m), PTR)
        self._keep = (evs, ve)
        self.disp(effProcessEvents, 0, 0, C.cast(C.pointer(ve), PTR))

    def run(self, frames=None, events=None):
        """Process one block; returns (left, right) lists."""
        frames = frames or self.block
        self.midi(events or [])
        for b in self._bufs:
            C.memset(b, 0, C.sizeof(b))
        self.a.processReplacing(self.e, self._ins, self._outs, frames)
        return list(self._bufs[0][:frames]), list(self._bufs[1][:frames])

    def render(self, seconds, events_at=None):
        """Render seconds of audio; events_at: {block_index: [(delta,b0,b1,b2)]}."""
        L, R = [], []
        nb = int(math.ceil(seconds * self.sr / self.block))
        for k in range(nb):
            l, r = self.run(events=(events_at or {}).get(k))
            L += l
            R += r
        return L, R

    def chunk(self):
        p = PTR()
        n = self.disp(effGetChunk, 0, 0, C.cast(C.pointer(p), PTR))
        return C.string_at(p, n)

    def set_chunk(self, data):
        buf = C.create_string_buffer(data, len(data))
        return self.disp(effSetChunk, 0, len(data), C.cast(buf, PTR))


# ------------------------------------------------------------------ analysis
def pitch_hz(x, sr, lo=40.0, hi=2000.0):
    """Fundamental by normalised autocorrelation with parabolic interpolation."""
    import numpy as np
    x = np.asarray(x, dtype=np.float64)
    x = x - x.mean()
    n = len(x)
    if n < 256 or not np.any(x):
        return 0.0
    f = np.fft.rfft(x, 2 * n)
    ac = np.fft.irfft(f * np.conj(f))[:n]
    ac /= ac[0] if ac[0] else 1.0
    a, b = int(sr / hi), min(n - 2, int(sr / lo))
    seg = ac[a:b]
    # first strong peak (avoid octave errors): the earliest local max above 0.8 of the best
    best = seg.max()
    k = None
    for i in range(1, len(seg) - 1):
        if seg[i] >= seg[i - 1] and seg[i] >= seg[i + 1] and seg[i] >= 0.85 * best:
            k = i
            break
    if k is None:
        k = int(seg.argmax())
    i = k + a
    y0, y1, y2 = ac[i - 1], ac[i], ac[i + 1]
    den = y0 - 2 * y1 + y2
    off = 0.5 * (y0 - y2) / den if den else 0.0
    return sr / (i + off)


def cents(f, ref):
    return 1200.0 * math.log2(f / ref) if f > 0 and ref > 0 else float("nan")
