/* 0x08972014 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -funroll-loops. */
int func_08972014(const char* s){ int n = 0; int i; if (s[0] != '*') return -1; for (i = 1; i < 10; i++) { n *= 10; n += s[i] - '0'; } return n; }
