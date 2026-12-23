#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
extern "C" char D_08A1FAC8[1];
extern "C" void func_08956E5C(void *, int);

inline void *operator new(unsigned, void *p){ return p; }
struct A { A(){ func_08956E5C(this, 0); } int x[4]; };
struct R { A *p; R(A *q) : p(q) {} };
extern "C" A *func_08957990(void){ g_GameState.f2C = 0; A *z = 0; R r(z); void *m = Heap_NewTaggedOrFail(Heap_Get(3), 8, 2, 0x10, D_08A1FAC8, 0x9E); A *res = r.p; if (m) res = new (m) A; return res; }
