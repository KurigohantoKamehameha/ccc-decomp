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
BattleUnit *BattleUnit_Ctor(BattleUnit *s, int arg)
{
    s->actor = 0;
    s->foe = 0;
    s->master = 0;
    s->servant = 0;
    s->prop = 0;
    s->params.f0 = 0;
    s->params.id = -1;
    s->params.f8 = 0;
    s->params.fC = s->params.f10 = 0;
    s->params.f14 = 0;
    s->params.f18 = s->params.f1C = 0.0f;
    s->params.f20 = s->params.f24 = s->params.f28 = s->params.f2C = 0.0f;
    s->params.f34 = s->params.f38 = 0;
    s->params.f30 = -1.0f;
    Li(&s->pendingEntries, 0x2C);
    s->fF4 = s->fEC = 0;
    s->fF0 = -1;
    s->fF8 = s->fFC = s->f100 = -1;
    s->f104 = 0;
    s->script = (void *)(s->f108 = 0);
    s->f11B4 = s->f11B8 = s->f11BC = s->f11C0 = s->f11C4 = s->f11C8 = s->f11CC = s->f11D0 = 0;
    Li(&s->patterns, 0x6C);
    Li(&s->cameraEvents, 0x1C);
    Li(&s->events11DC, 0x20);
    Li(&s->events11E0, 0x18);
    Li(&s->events11E8, 0x14);
    Li(&s->events11EC, 0x18);
    Li(&s->effectEvents, 0x34);
    Li(&s->events11F4, 0x18);
    Li(&s->events11F8, 0x18);
    Li(&s->events11FC, 0x14);
    Li(&s->events1200, 0x14);
    Li(&s->handEvents, 0x18);
    Li(&s->weaponEvents, 0x18);
    Li(&s->events120C, 0x14);
    Li(&s->events1210, 0x14);
    Li(&s->events1214, 0x1C);
    Li(&s->events1218, 0x14);
    Li(&s->events121C, 0x20);
    Li(&s->events1220, 0x18);
    Li(&s->events1224, 0x18);
    Li(&s->events1228, 0x18);
    Li(&s->events122C, 0x14);
    Li(&s->moveEvents, 0x24);
    Li(&s->events1234, 0x1C);
    Li(&s->events1238, 0x1C);
    Li(&s->events123C, 0x20);
    Li(&s->textEvents, 0x74);
    Li(&s->events1244, 0x18);
s->f1258 = 0; Li(&s->messages, 0x50); Vec3WA *bq = &s->f1280; s->f1268 = s->f126C = s->f1270 = s->f1274 = s->f1278 = -1; s->f1260 = -1; s->f1264 = 0; Vs(bq);    s->f1290 = 1;
    s->f1291 = 0;
    s->f12A8 = -1;
    s->f12AC = s->f12B0 = s->f12B4 = -1;
    s->f12A4 = 0;
    s->f12B8 = s->f12BC = 0;
    s->f12C4 = s->f12C0 = 0;
    s->f12E4 = 0;
    s->f12C8 = s->f12CC = s->f12D0 = s->f12D4 = s->f12D8 = s->f12DC = 0;
    s->f12E0 = 0.0f;
    s->houguPack = 0;
    Layout_Init((int *)s->layout);
    s->downed = 0;
    Li(&s->files, 0xC);
    Li(&s->effectHandles, 0x1C);
    s->fieldLink = 0;
    s->f1384 = -1;
    BattleUnit_Reset(s, arg);
    return s;
}
}
