/* 0x08999EF8 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0 -frename-registers. */
extern int D_08AF486C[4];
int sceAudioSetChannelDataLen(int, int);
int func_08999EF8(unsigned int ch, unsigned int len){ if (ch >= 4) return 0x80440010; if (len - 0x40 > 0xFF80) return 0x80440011; if (len & 0x3f) return 0x80440011; return sceAudioSetChannelDataLen(D_08AF486C[ch], len); }
