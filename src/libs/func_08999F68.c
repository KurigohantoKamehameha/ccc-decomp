/* 0x08999F68 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
extern int D_08AF486C[4];
int sceAudioOutputPannedBlocking(int, int, int, void*);
int func_08999F68(unsigned int ch, unsigned int l, unsigned int r, void* buf){ if (ch >= 4) return 0x80440010; if (l > 0x8000) return 0x8044000A; if (r > 0x8000) return 0x8044000A; return sceAudioOutputPannedBlocking(D_08AF486C[ch], l, r, buf); }
