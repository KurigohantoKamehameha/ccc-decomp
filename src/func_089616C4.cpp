struct S { char pad[0x18]; int v; };
extern "C" S* func_0895DFB8(int, int, int, int);
extern "C" int func_089616C4(int a, int b, int c, int d){ S* p = func_0895DFB8(a, b, c, d); if (!p) return 0; return p->v; }
