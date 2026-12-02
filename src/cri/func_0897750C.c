struct I { int p[6]; int f18; int q; }; int func_0896E918(int, struct I*);
long long func_0897750C(long long x){ struct I st; if (func_0896E918(0, &st) != 0) return x; return (x + (st.f18 - 1)) / st.f18 * st.f18; }
