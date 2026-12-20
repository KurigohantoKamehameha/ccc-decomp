#include "game/funcs.h"
#include "game/protos.h"
struct M { float m[16]; };
extern "C" M D_08AAE900[];
extern "C" M* D_08A29724;
extern "C" void func_088E3204(M*);
extern "C" void func_088E32CC(void){ if (D_08A29724 > D_08AAE900) { D_08A29724--; func_088E3204(D_08A29724); } else { M m; Vfpu_Mat4Identity(&m); func_088E3204(&m); } }
