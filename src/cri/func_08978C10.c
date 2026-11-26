/* 0x08978C10 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
int func_08978C68(int, int*);
int func_08978C10(int a, int* out){ int t; int r = func_08978C68(a, &t); switch (t) { case 0: case 1: case 2: *out = 0; break; case 3: *out = 7; break; default: *out = -1; break; } return r; }
