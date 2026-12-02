struct S { char pad[0x3E0]; int v; };
extern "C" S* Battle_Get(int, int, int, int);
extern "C" int func_0884C694(int a, int b, int c, int d){ S* p = Battle_Get(a, b, c, d); if (!p) return 0; return p->v; }
