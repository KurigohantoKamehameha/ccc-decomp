#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

extern "C" Mat4 D_08AAE900[];
extern "C" Mat4* D_08A29724;
extern "C" void Gfx_SetWorldMatrix(Mat4*);
extern "C" void Gfx_PopMatrix(void){ if (D_08A29724 > D_08AAE900) { D_08A29724--; Gfx_SetWorldMatrix(D_08A29724); } else { Mat4 m; Vfpu_Mat4Identity(&m); Gfx_SetWorldMatrix(&m); } }
