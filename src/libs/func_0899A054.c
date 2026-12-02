extern int D_08AF486C[4]; int sceAudioChangeChannelConfig(int, int);
int func_0899A054(unsigned int ch, int fmt){ if (ch >= 4) return 0x80440010; return sceAudioChangeChannelConfig(D_08AF486C[ch], fmt); }
