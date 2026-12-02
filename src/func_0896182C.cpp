struct S { char pad[0xC]; int v; };
extern "C" S* func_0895DFB8(int, int, int, int);
extern "C" int func_0896182C(int a, int b, int c, int d){ S* p = func_0895DFB8(a, b, c, d); if (!p) return 0; return p->v; }
