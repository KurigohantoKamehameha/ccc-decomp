/* 0x0897B170 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -fno-cse-follow-jumps. */
extern char D_08A23A4C[1]; void func_08984A78(int, const char*, int); int func_0897B3D0(void*, long long, long long, long long, long long);
int func_0897B170(void* p, long long a, long long b, long long c, long long d){ if (p != 0) return func_0897B3D0(p, a, b, c, d); func_08984A78(0, D_08A23A4C, -2); return -2; }
