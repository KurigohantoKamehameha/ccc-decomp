struct S { char pad[0x104]; char v[4]; };
extern "C" S* BgField_Get(int, int, int, int);
extern "C" void* func_08961C5C(int a, int b, int c, int d){ S* p = BgField_Get(a, b, c, d); if (!p) return 0; return p->v; }
