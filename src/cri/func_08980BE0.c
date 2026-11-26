/* 0x08980BE0 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -fno-cse-follow-jumps. */
int func_08980BE0(char c){ int t; if (c) { t = c; t = t - 'a'; } else { t = c; t = t - 'a'; } if ((unsigned char)t < 26) return (char)(c - 32); if (c == '\\') return '/'; return c; }
