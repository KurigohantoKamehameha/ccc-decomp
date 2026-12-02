struct S { char pad[0x3E0]; int v; };
extern "C" S* func_0884C7F8(int, int, int, int);
extern "C" int func_0884C694(int a, int b, int c, int d){ S* p = func_0884C7F8(a, b, c, d); if (!p) return 0; return p->v; }
