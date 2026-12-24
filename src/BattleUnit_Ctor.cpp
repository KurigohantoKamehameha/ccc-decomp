#include "game/battle.h"
#include "game/vec.h"
#include "game/layout.h"

extern "C" {

int *Mem_New(int); void Layout_Init(void *); void BattleUnit_Reset(BattleUnit *, int);
struct Al { };
inline int *Nw(const Al &, int n) { return Mem_New(n); }
inline void Li2(int *p, int n, const Al &a) { *p = 0; int k = n; int *q = Nw(Al(), k); q[0] = (int)q; q[1] = (int)q; *p = (int)q; }
inline void Li(int *p, int n) { Li2(p, n, Al()); }
inline void SetV(Vec3WA &o, float x, float y, float z) { Vec3WA t; t.x = x; t.y = y; t.z = z; o = t; }
inline Vec3WA Vz(float x, float y, float z) { Vec3WA t; t.x = x; t.y = y; t.z = z; return t; }
inline void Vs(Vec3WA *q) { Vec3WA t; t.x = t.y = t.z = 0.0f; *q = t; }
inline void Vr(Vec3WA &q) { Vec3WA t; t.x = t.y = t.z = 0.0f; q = t; }
struct Q { int n; char p[0x18]; Vec3WA v; };
inline void Vx(int *p, int n) { Q *q = (Q *)p; q->n = n; Vec3WA t; t.x = t.y = t.z = 0.0f; q->v = t; }
BattleUnit *BattleUnit_Ctor(BattleUnit *unit, int arg)
{
    unit->actor = 0;
    unit->foe = 0;
    unit->master = 0;
    unit->servant = 0;
    unit->prop = 0;
    unit->params.f0 = 0;
    unit->params.id = -1;
    unit->params.f8 = 0;
    unit->params.fC = unit->params.f10 = 0;
    unit->params.f14 = 0;
    unit->params.f18 = unit->params.f1C = 0.0f;
    unit->params.f20 = unit->params.f24 = unit->params.f28 = unit->params.f2C = 0.0f;
    unit->params.f34 = unit->params.f38 = 0;
    unit->params.f30 = -1.0f;
    Li(&unit->pendingEntries, 0x2C);
    unit->fF4 = unit->fEC = 0;
    unit->fF0 = -1;
    unit->fF8 = unit->fFC = unit->f100 = -1;
    unit->f104 = 0;
    unit->script = (void *)(unit->f108 = 0);
    unit->houguCond1 = unit->houguJoin1 = unit->houguCond2 = unit->houguJoin2 = unit->houguCond3 = unit->houguValue1 = unit->houguValue2 = unit->houguValue3 = 0;
    Li(&unit->patterns, 0x6C);
    Li(&unit->cameraEvents, 0x1C);
    Li(&unit->events11DC, 0x20);
    Li(&unit->events11E0, 0x18);
    Li(&unit->events11E8, 0x14);
    Li(&unit->events11EC, 0x18);
    Li(&unit->effectEvents, 0x34);
    Li(&unit->events11F4, 0x18);
    Li(&unit->events11F8, 0x18);
    Li(&unit->events11FC, 0x14);
    Li(&unit->events1200, 0x14);
    Li(&unit->handEvents, 0x18);
    Li(&unit->weaponEvents, 0x18);
    Li(&unit->events120C, 0x14);
    Li(&unit->events1210, 0x14);
    Li(&unit->events1214, 0x1C);
    Li(&unit->events1218, 0x14);
    Li(&unit->events121C, 0x20);
    Li(&unit->events1220, 0x18);
    Li(&unit->events1224, 0x18);
    Li(&unit->events1228, 0x18);
    Li(&unit->events122C, 0x14);
    Li(&unit->moveEvents, 0x24);
    Li(&unit->events1234, 0x1C);
    Li(&unit->events1238, 0x1C);
    Li(&unit->events123C, 0x20);
    Li(&unit->textEvents, 0x74);
    Li(&unit->events1244, 0x18);
unit->chainRateBonus = 0; Li(&unit->messages, 0x50); Vec3WA *bq = &unit->f1280; unit->f1268 = unit->f126C = unit->f1270 = unit->f1274 = unit->f1278 = -1; unit->f1260 = -1; unit->f1264 = 0; Vs(bq);    unit->f1290 = 1;
    unit->f1291 = 0;
    unit->f12A8 = -1;
    unit->f12AC = unit->f12B0 = unit->f12B4 = -1;
    unit->f12A4 = 0;
    unit->f12B8 = unit->f12BC = 0;
    unit->f12C4 = unit->f12C0 = 0;
    unit->f12E4 = 0;
    unit->f12C8 = unit->f12CC = unit->f12D0 = unit->f12D4 = unit->f12D8 = unit->f12DC = 0;
    unit->f12E0 = 0.0f;
    unit->houguPack = 0;
    Layout_Init((int *)unit->layout);
    unit->downed = 0;
    Li(&unit->files, 0xC);
    Li(&unit->effectHandles, 0x1C);
    unit->fieldLink = 0;
    unit->f1384 = -1;
    BattleUnit_Reset(unit, arg);
    return unit;
}
}
