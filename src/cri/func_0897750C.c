/* 0x0897750C — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
struct I { int p[6]; int f18; int q; }; int func_0896E918(int, struct I*);
long long func_0897750C(long long x){ struct I st; if (func_0896E918(0, &st) != 0) return x; return (x + (st.f18 - 1)) / st.f18 * st.f18; }
