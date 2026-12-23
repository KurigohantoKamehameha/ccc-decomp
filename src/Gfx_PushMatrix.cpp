#include "game/vec.h"

extern "C" Mat4 D_08AAE900[];
extern "C" Mat4* D_08A29724;
extern "C" void Gfx_SetWorldMatrix(Mat4*);
extern "C" void sceVfpuMemcpy(void*, const void*, int);
extern "C" void Gfx_PushMatrix(Mat4* m){ if (D_08A29724 < D_08AAE900 + 32) { D_08A29724++; sceVfpuMemcpy(D_08A29724, m, 0x40); Gfx_SetWorldMatrix(m); } else { Gfx_SetWorldMatrix(m); } }
