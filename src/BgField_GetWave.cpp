struct S { char pad[0xE0]; char v[4]; };
extern "C" S* BgField_Get(int, int, int, int);
extern "C" void* BgField_GetWave(int a, int b, int c, int d){ S* p = BgField_Get(a, b, c, d); if (!p) return 0; return p->v; }
