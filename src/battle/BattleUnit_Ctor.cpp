#include "game/mem_funcs.h"
#include "game/battle.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/battle_unit_funcs.h"

extern "C" {

struct Al {};

inline int *Nw(const Al &, int n)
{
    return (int *)Mem_New(n);
}

inline void Li2(int *p, int n, const Al &a)
{
    *p = 0;
    int k = n;
    int *q = Nw(Al(), k);
    q[0] = (int)q;
    q[1] = (int)q;
    *p = (int)q;
}

inline void Li(int *p, int n)
{
    Li2(p, n, Al());
}

inline void SetV(Vec3WA &o, float x, float y, float z)
{
    Vec3WA t;
    t.x = x;
    t.y = y;
    t.z = z;
    o = t;
}

inline Vec3WA Vz(float x, float y, float z)
{
    Vec3WA t;
    t.x = x;
    t.y = y;
    t.z = z;
    return t;
}

inline void Vs(Vec3WA *result)
{
    Vec3WA t;
    t.x = t.y = t.z = 0.0f;
    *result = t;
}

inline void Vr(Vec3WA &q)
{
    Vec3WA t;
    t.x = t.y = t.z = 0.0f;
    q = t;
}

struct Q {
    int n;
    char p[0x18];
    Vec3WA v;
};

inline void Vx(int *p, int n)
{
    Q *q = (Q *)p;
    q->n = n;
    Vec3WA t;
    t.x = t.y = t.z = 0.0f;
    q->v = t;
}

BattleUnit *BattleUnit_Ctor(BattleUnit *unit, int arg)
{
    unit->actor = 0;
    unit->foe = 0;
    unit->master = 0;
    unit->servant = 0;
    unit->prop = 0;
    unit->params.preview = 0;
    unit->params.id = -1;
    unit->params.crit = 0;
    unit->params.hp = unit->params.mp = 0;
    unit->params.reduction = 0;
    unit->params.magicAttackMod = unit->params.magicDefenseMod = 0.0f;
    unit->params.attackMod = unit->params.defenseMod = unit->params.critMod = unit->params.targetCritMod = 0.0f;
    unit->params.damageCut = unit->params.startHp = 0;
    unit->params.multiplier = -1.0f;
    Li(&unit->pendingEntries, 0x2C);
    unit->hitSource = unit->hitDamage = 0;
    unit->hitAction = -1;
    unit->hitSound = unit->hitBone = unit->hitEffect = -1;
    unit->hitCmdKind = 0;
    unit->script = (void *)(unit->hitExtra = 0);
    unit->houguCond1 = unit->houguJoin1 = unit->houguCond2 = unit->houguJoin2 = unit->houguCond3 = unit->houguValue1 =
        unit->houguValue2 = unit->houguValue3 = 0;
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
    unit->chainRateBonus = 0;
    Li(&unit->messages, 0x50);
    Vec3WA *bq = &unit->skillHitPosition;
    unit->skillHitSound = unit->skillHitBone = unit->skillHitEffect = unit->skillHitAddsEffect = unit->skillHitAction =
        -1;
    unit->skillHitFrame = -1;
    unit->skillHitSource = 0;
    Vs(bq);
    unit->skillHitApplies = 1;
    unit->skillHitMode = 0;
    unit->support.source.kind = -1;
    unit->support.source.category = unit->support.source.item = unit->support.source.skill = -1;
    unit->support.preview = 0;
    unit->support.hp = unit->support.mp = 0;
    unit->support.recovery = unit->support.reduction = 0;
    unit->support.defense = 0;
    unit->support.effects[0] = unit->support.effects[1] = unit->support.effects[2] = unit->support.effects[3] =
        unit->support.effects[4] = unit->support.effects[5] = 0;
    unit->support.resistance = 0.0f;
    unit->houguPack = 0;
    Layout_Init((Layout *)((int *)unit->layout));
    unit->downed = 0;
    Li(&unit->files, 0xC);
    Li(&unit->effectHandles, 0x1C);
    unit->fieldLink = 0;
    unit->patternIndex = -1;
    BattleUnit_Reset(unit, arg);
    return unit;
}
}
