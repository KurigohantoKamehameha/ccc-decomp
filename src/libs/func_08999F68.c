extern int D_08AF486C[4];
int sceAudioOutputPannedBlocking(int, int, int, void*);
int func_08999F68(unsigned int ch, unsigned int l, unsigned int r, void* buf){ if (ch >= 4) return 0x80440010; if (l > 0x8000) return 0x8044000A; if (r > 0x8000) return 0x8044000A; return sceAudioOutputPannedBlocking(D_08AF486C[ch], l, r, buf); }
