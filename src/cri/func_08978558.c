/* 0x08978558 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
int func_08978BF8(int); int func_08984BB0(int,int);
int func_08978558(int n){ int r; if (n <= 0) return 0; r = func_08978BF8(n); if (r < 24) r = 24; return func_08984BB0(r, n); }
