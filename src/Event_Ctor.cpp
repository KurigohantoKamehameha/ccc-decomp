#include "game/script.h"

extern "C" void *Mem_New(int);
inline void *operator new(unsigned n) { return Mem_New(n); }
struct H { int v; H(int x) : v(x) {} };
struct X { char d[0x2D00]; X(); };
struct O { int f0; int f4; char a8[0x78]; int f80; unsigned char f84; char p85[3]; H f88[20]; int fD8; unsigned char fDC; char pDD[3]; char fE0[0xE0]; X *f1C0; unsigned char f1C4; };
extern "C" char EventActorRestore_Ctor[], EventHiddenActor_Ctor[];
extern "C" void __vec_new(void *, int, int, void *); extern "C" void Event_PrepareScript(O *);
extern "C" O *Event_Ctor(O *o, int a){ int i; o->f0 = 4; o->f4 = 0; __vec_new(o->a8, 10, 0xC, EventActorRestore_Ctor); o->f80 = 0; o->f84 = 0; __vec_new(o->f88, 20, 4, EventHiddenActor_Ctor); o->fD8 = 0; o->fDC = 0; Script_Init((Script *)o->fE0); o->f1C0 = 0; o->f1C4 = 0; o->f4 = a; o->f1C0 = new X; for (i = 0; i < 20; i++) o->f88[i] = H(-1); Event_PrepareScript(o); return o; }
