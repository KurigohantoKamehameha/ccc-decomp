#include "game/funcs.h"
struct S1;
struct S1 { char pad0[0x4]; int f4; int f8; };
extern "C" unsigned char D_08A29450;
extern "C" int __vec_delete(int, int, int, int, int, int);
extern "C" int Minimap_ClearEnemyFlags();
extern "C" int Minimap_Release(S1* p0){ if (!(p0->f4 == 0)) { __vec_delete(p0->f4, -1, 0x30, 0, 0x1, 0); p0->f4 = 0; } File_Free(p0->f8); int r2 = Minimap_ClearEnemyFlags(); D_08A29450 = 0; return r2; }
