/* 0x0899A090 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
extern int D_08AF486C[4]; int sceAudioGetChannelRestLength(int);
int func_0899A090(unsigned int ch){ if (ch >= 4) return 0x80440010; return sceAudioGetChannelRestLength(D_08AF486C[ch]); }
