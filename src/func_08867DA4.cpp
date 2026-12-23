#include "game/battle_unit.h"

extern "C" int func_08866618(BattleUnit*, int);
extern "C" int func_08842C6C(BattleUnit*, int, int, int, int, int);
extern "C" int func_088665CC(int, int);
extern "C" int Model_GetWorldMatrixById(void*, int, void*);
extern "C" int func_08867DA4(BattleUnit* p0, int p1, int p2, int p3, int p4, int p5){ if (p2 < 0) { return 0; } int r0 = func_08866618(p0, p5); if (r0 != 0) { func_08842C6C(p0, p1, p2, p3, p4, 0); int r2 = func_088665CC(p1, p0->kind); if (r2 == 0) { return r0; } Model_GetWorldMatrixById(((char*)p0->actor + 1008), 0, ((char*)p0 + 4464)); return r0; } return r0; }
