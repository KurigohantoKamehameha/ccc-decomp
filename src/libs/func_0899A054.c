/* 0x0899A054 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -frename-registers. */
extern int D_08AF486C[4]; int sceAudioChangeChannelConfig(int, int);
int func_0899A054(unsigned int ch, int fmt){ if (ch >= 4) return 0x80440010; return sceAudioChangeChannelConfig(D_08AF486C[ch], fmt); }
