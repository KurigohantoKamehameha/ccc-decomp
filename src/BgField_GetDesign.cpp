struct S { char pad[0x80]; int v; };
extern "C" S* BgField_Get(int, int, int, int);
extern "C" int BgField_GetDesign(int a, int b, int c, int d){ S* p = BgField_Get(a, b, c, d); if (!p) return 0; return p->v; }
