// Tone Bands — four-band parametric EQ (low shelf, two peaks, high shelf).
// SPDX-License-Identifier: MIT
// Pure Zen by AC3 Technologies.

#ifndef PUREZEN_FX_TONE_BANDS_H
#define PUREZEN_FX_TONE_BANDS_H

#include "detail/dsp.h"

namespace purezen {
namespace fx {

struct ToneBands {
    static constexpr const char* kName = "Tone Bands";
    static constexpr int kNumParams = 11;
    enum Param {
        kLoFreq = 0,
        kLoGain,
        kMid1Freq,
        kMid1Gain,
        kMid1Q,
        kMid2Freq,
        kMid2Gain,
        kMid2Q,
        kHiFreq,
        kHiGain,
        kOutput
    };

    static constexpr detail::ParamInfo kTable[kNumParams] = {
        {"Lo Freq",  0.40f, detail::ParamInfo::Scale::Log, 20.0f,  500.0f,  "Hz", nullptr, 0},
        {"Lo Gain",  0.50f, detail::ParamInfo::Scale::Lin, -24.0f, 24.0f,   "dB", nullptr, 0},
        {"Mid1 Freq",0.40f, detail::ParamInfo::Scale::Log, 100.0f, 4000.0f, "Hz", nullptr, 0},
        {"Mid1 Gain",0.50f, detail::ParamInfo::Scale::Lin, -24.0f, 24.0f,   "dB", nullptr, 0},
        {"Mid1 Q",   0.20f, detail::ParamInfo::Scale::Log, 0.50f,  16.0f,   "",   nullptr, 0},
        {"Mid2 Freq",0.45f, detail::ParamInfo::Scale::Log, 500.0f, 8000.0f, "Hz", nullptr, 0},
        {"Mid2 Gain",0.50f, detail::ParamInfo::Scale::Lin, -24.0f, 24.0f,   "dB", nullptr, 0},
        {"Mid2 Q",   0.20f, detail::ParamInfo::Scale::Log, 0.50f,  16.0f,   "",   nullptr, 0},
        {"Hi Freq",  0.55f, detail::ParamInfo::Scale::Log, 2000.0f,16000.0f,"Hz", nullptr, 0},
        {"Hi Gain",  0.50f, detail::ParamInfo::Scale::Lin, -24.0f, 24.0f,   "dB", nullptr, 0},
        {"Output",   0.50f, detail::ParamInfo::Scale::Lin, -24.0f, 24.0f,   "dB", nullptr, 0},
    };

    static const char* name() { return kName; }
    static int numParams() { return kNumParams; }
    static const detail::ParamInfo* paramTable() { return kTable; }
    static const char* paramName(int id) {
        return ((unsigned)id < (unsigned)kNumParams) ? kTable[id].name : "";
    }
    static float paramDefault(int id) {
        return ((unsigned)id < (unsigned)kNumParams) ? kTable[id].defaultNorm : 0.0f;
    }
    static int formatDisplay(int id, float norm, char* out, int maxLen) {
        if ((unsigned)id >= (unsigned)kNumParams)
            return std::snprintf(out ? out : (char*)"", maxLen > 0 ? (std::size_t)maxLen : 0, "?");
        // Q has no unit — show two decimals.
        if (id == kMid1Q || id == kMid2Q) {
            const float v = detail::physicalValue(kTable[id], detail::clampf(norm, 0.0f, 1.0f));
            return std::snprintf(out, (std::size_t)maxLen, "%.2f", (double)v);
        }
        return detail::formatParam(kTable[id], norm, out, maxLen);
    }

    ToneBands() { setDefaults(); }

    void setDefaults() {
        for (int i = 0; i < kNumParams; ++i) {
            target_[i] = kTable[i].defaultNorm;
            sm_[i].snap(target_[i]);
        }
    }

    void prepare(double sampleRate, int maxBlock) {
        sr_ = detail::clampSr(sampleRate);
        (void)maxBlock;
        for (int i = 0; i < kNumParams; ++i) {
            sm_[i].setTime(18.0f, sr_);
            sm_[i].snap(target_[i]);
        }
        reset();
        updateCoeffs(true);
    }

    void reset() {
        for (int b = 0; b < 4; ++b) {
            eqL_[b].reset();
            eqR_[b].reset();
        }
        for (int i = 0; i < kNumParams; ++i) sm_[i].snap(target_[i]);
        updateCoeffs(true);
        sampAccum_ = 0;
    }

    void setParam(int id, float value) {
        if ((unsigned)id >= (unsigned)kNumParams) return;
        target_[id] = detail::clampf(value, 0.0f, 1.0f);
        sm_[id].setTarget(target_[id]);
    }

    void process(float* L, float* R, int n) {
        if (!L || !R || n <= 0) return;
        detail::NoDenormalsScope ftz;
        (void)ftz;

        for (int i = 0; i < n; ++i) {
            for (int p = 0; p < kNumParams; ++p) sm_[p].process();

            // Rebuild coefficients every 32 samples while any param is moving, else once.
            bool moving = false;
            for (int p = 0; p < kNumParams; ++p)
                if (sm_[p].isSmoothing()) { moving = true; break; }
            if (moving) {
                if ((sampAccum_++ & 31) == 0) updateCoeffs(false);
            } else if (sampAccum_ != 0) {
                updateCoeffs(false);
                sampAccum_ = 0;
            }

            float xL = L[i];
            float xR = R[i];
            for (int b = 0; b < 4; ++b) {
                xL = eqL_[b].process(xL);
                xR = eqR_[b].process(xR);
            }
            const float g = outGain_;
            L[i] = detail::safetyClip(xL * g);
            R[i] = detail::safetyClip(xR * g);
        }
    }

private:
    void updateCoeffs(bool /*force*/) {
        const float loF  = detail::physicalValue(kTable[kLoFreq],   sm_[kLoFreq].value());
        const float loG  = detail::physicalValue(kTable[kLoGain],   sm_[kLoGain].value());
        const float m1F  = detail::physicalValue(kTable[kMid1Freq], sm_[kMid1Freq].value());
        const float m1G  = detail::physicalValue(kTable[kMid1Gain], sm_[kMid1Gain].value());
        const float m1Q  = detail::physicalValue(kTable[kMid1Q],    sm_[kMid1Q].value());
        const float m2F  = detail::physicalValue(kTable[kMid2Freq], sm_[kMid2Freq].value());
        const float m2G  = detail::physicalValue(kTable[kMid2Gain], sm_[kMid2Gain].value());
        const float m2Q  = detail::physicalValue(kTable[kMid2Q],    sm_[kMid2Q].value());
        const float hiF  = detail::physicalValue(kTable[kHiFreq],   sm_[kHiFreq].value());
        const float hiG  = detail::physicalValue(kTable[kHiGain],   sm_[kHiGain].value());
        const float outD = detail::physicalValue(kTable[kOutput],   sm_[kOutput].value());

        const auto c0 = detail::BiquadCoeffs::lowShelf(sr_, loF, 0.7071f, loG);
        const auto c1 = detail::BiquadCoeffs::peak(sr_, m1F, m1Q, m1G);
        const auto c2 = detail::BiquadCoeffs::peak(sr_, m2F, m2Q, m2G);
        const auto c3 = detail::BiquadCoeffs::highShelf(sr_, hiF, 0.7071f, hiG);
        eqL_[0].setCoeffs(c0); eqR_[0].setCoeffs(c0);
        eqL_[1].setCoeffs(c1); eqR_[1].setCoeffs(c1);
        eqL_[2].setCoeffs(c2); eqR_[2].setCoeffs(c2);
        eqL_[3].setCoeffs(c3); eqR_[3].setCoeffs(c3);
        outGain_ = detail::dbToGain(outD);
    }

    double sr_ = 44100.0;
    float target_[kNumParams] {};
    detail::Smoother sm_[kNumParams];
    detail::Biquad eqL_[4], eqR_[4];
    float outGain_ = 1.0f;
    int sampAccum_ = 0;
};

} // namespace fx
} // namespace purezen

#endif
