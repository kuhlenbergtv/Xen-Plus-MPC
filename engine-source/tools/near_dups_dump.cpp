// Dump every factory program's 864 tone params (normalized) as TSV, for tools/near_dups.py.
// Usage: near_dups_dump <pure-zen.so> > progs.tsv
#include "mpc_vst2_abi.h"
#include <dlfcn.h>
#include <cstdio>
static VstIntPtr master(AEffect*, VstInt32 op, VstInt32, VstIntPtr, void*, float) { return op == audioMasterVersion ? 2400 : 0; }
int main(int, char** argv) {
    void* h = dlopen(argv[1], RTLD_NOW); if (!h) { fprintf(stderr, "%s\n", dlerror()); return 1; }
    auto m = (AEffect* (*)(audioMasterCallback))dlsym(h, "VSTPluginMain");
    AEffect* e = m(master);
    e->dispatcher(e, effOpen, 0, 0, nullptr, 0);
    e->dispatcher(e, effSetSampleRate, 0, 0, nullptr, 44100.f);
    e->dispatcher(e, effSetBlockSize, 0, 128, nullptr, 0);
    for (int p = 0; p < e->numPrograms; p++) {
        e->dispatcher(e, effSetProgram, 0, p, nullptr, 0);
        char nm[64] = {}; e->dispatcher(e, effGetProgramName, 0, 0, nm, 0);
        printf("%d\t%s", p, nm);
        for (int i = 0; i < 864; i++) printf("\t%.6f", e->getParameter(e, i));
        printf("\n");
    }
    return 0;
}
