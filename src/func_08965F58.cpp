/* 0x08965F58 — matches SNC 1.2.7503.0 -O2 CPP. */
struct FL { unsigned f; };
struct T { struct FL *fl; char pad[0x6C]; char m[4]; };
extern "C" int D_08A2B604;
extern "C" struct T *func_0896595C(int);
extern "C" void func_088E3D6C(void *);
extern "C" void func_08965F58(void){ for (int i = 0; i < D_08A2B604; i++) { struct T *t = func_0896595C(i); if (t && (t->fl->f & 0x1000)) func_088E3D6C(t->m); } }

