extern int D_08AF486C[4]; int sceAudioGetChannelRestLength(int);
int func_0899A090(unsigned int ch){ if (ch >= 4) return 0x80440010; return sceAudioGetChannelRestLength(D_08AF486C[ch]); }
