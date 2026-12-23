#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

extern "C" Mat4 D_08AAE900[];
extern "C" Mat4* D_08A29724;
extern "C" void func_088E3204(Mat4*);
extern "C" void func_088E32CC(void){ if (D_08A29724 > D_08AAE900) { D_08A29724--; func_088E3204(D_08A29724); } else { Mat4 m; Vfpu_Mat4Identity(&m); func_088E3204(&m); } }
