struct G { int f0; int f4; int f8; int fC; int f10; int f14; int f18; int f1C; unsigned char b20; char p[3]; int f24; unsigned char b28; unsigned char b29; };
extern "C" G* Binder_Get(void);
extern "C" void Binder_CheckErrorKind(void){ G* g = Binder_Get(); switch (g->f24) { case 0: break; case 1: break; case 2: break; case 3: break; case 4: break; } }
