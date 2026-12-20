#include "game/layout.h"
Layout;

extern "C" int func_088B9B28(Layout*, int);
extern "C" int __vec_delete(int, int, int, int, int, int);
extern "C" int func_088B9AD8(Layout*);
extern "C" int Layout_Release(Layout* p0){ if (!(p0->visible != 0)) { func_088B9B28(p0, p0->fC); } p0->f14 = -1; p0->f10 = -1; p0->fC = -1; if (!(p0->f20 == 0)) { __vec_delete(p0->f20, -1, 0x8, 0, 0x1, 0); p0->f20 = 0; } if (!(p0->f1C == 0)) { __vec_delete(p0->f1C, -1, 0x30, 0, 0x1, 0); p0->f1C = 0; } int r3 = func_088B9AD8(p0); return r3; }
