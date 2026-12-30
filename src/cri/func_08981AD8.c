struct S { char p[0x18]; int f18; }; long long func_08981E98(struct S*, int, int, unsigned short); long long func_08981B14(struct S*, int, int, unsigned short);
long long func_08981AD8(struct S* s, int a, int b, unsigned short c){ if (s->f18 > 0) return func_08981E98(s, a, b, c); return func_08981B14(s, a, b, c); }
