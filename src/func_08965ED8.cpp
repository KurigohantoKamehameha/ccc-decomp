/* 0x08965ED8 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct FL { unsigned f; };
struct T { struct FL *fl; char pad[0x6C]; char m[4]; };
extern "C" int D_08A2B604;
extern "C" struct T *func_0896595C(int);
extern "C" void func_088E3D3C(void *);
extern "C" void func_08965ED8(void){ for (int i = 0; i < D_08A2B604; i++) { struct T *t = func_0896595C(i); if (t && (t->fl->f & 0x1000)) func_088E3D3C(t->m); } }

