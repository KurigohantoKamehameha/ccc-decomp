/* 0x0897C538 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
extern char D_08A23E58[1], D_08A23E64[1]; void func_08984A78(int, const char*, int); void func_0897C70C(int, int); struct S { char p[0xA8]; int fA8; };
int func_0897C538(struct S* s, int x, long long t){ { int bad_ = s == 0; if (bad_) { func_08984A78(0, D_08A23E58, -2); return -2; } } if (t <= 0) { func_08984A78(0, D_08A23E64, -2); return -2; } if (t > 0x7FFFFFFF) t = 0x7FFFFFFF; func_0897C70C(s->fA8, (int)t); return 0; }
