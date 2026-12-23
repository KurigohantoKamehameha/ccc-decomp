struct G { int f0; int f4; int f8; int fC; int f10; int f14; int f18; int f1C; unsigned char b20; char p[3]; int f24; unsigned char b28; unsigned char b29; };
extern "C" G* Binder_Get(void);
extern "C" int criFsBinder_Unbind(int);
extern "C" int Binder_Unbind(void){ G* g = Binder_Get(); int r = 0; if (g->fC) { r = criFsBinder_Unbind(g->fC); if (!r) { g->fC = 0; g->f14 = 0; g->b20 = 0; } } return r; }
