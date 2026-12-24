#include "game/battle.h"
#include "game/vec_copy.h"

extern "C" {
void Vfpu_Vec3Sub(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Add(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Scale(Pos3W *, const Pos3W *, float);
void Vfpu_Vec3Normalize(Pos3W *, const Pos3W *);
}

struct R {
    int frame;
    BattleUnit *source;
    int sound, bone, effect, addsEffect, action;
    Pos3W v;
    unsigned char applies, mode;

    R(const R &o)
        : frame(o.frame), source(o.source), sound(o.sound), bone(o.bone), effect(o.effect), addsEffect(o.addsEffect),
          action(o.action), v(o.v), applies(o.applies), mode(o.mode)
    {
    }

    R() {}
};

struct A {
    unsigned char preview;
    int skill, crit, hp, mp, reduction;
    float magicAttackMod, magicDefenseMod, attackMod, defenseMod, critMod, targetCritMod, multiplier;
    int damageCut, startHp;
};

struct Bb {
    unsigned char preview;
    int v[16];
};

struct BattleUnitView : BattleUnit {
    void Rd(R *a) const
    {
        a->frame = skillHitFrame;
        a->source = (BattleUnit *)skillHitSource;
        a->sound = skillHitSound;
        a->bone = skillHitBone;
        a->effect = skillHitEffect;
        a->addsEffect = skillHitAddsEffect;
        a->action = skillHitAction;
        a->v.x = skillHitPosition.x;
        a->v.y = skillHitPosition.y;
        a->v.z = skillHitPosition.z;
        a->applies = skillHitApplies;
        a->mode = skillHitMode;
    }
};

struct Rq {
    A a;
    Bb b;

    Rq() {}

    Rq(A x, Bb y) : a(x), b(y) {}
};

extern "C" {
int SkillData_Get0A(int);
int SkillData_Get0C(int);
void Action_GetTargets(int *, int *, int *);
BattleUnit *BattleUnit_GetMasterOrServant(BattleUnit *, int);
void Flag_Split(int, int *, int *);
void BattleUnit_ApplySkill(BattleUnit *, BattleUnit *, R, A *);
void BattleUnit_ApplySupport(BattleUnit *, BattleUnit *, R, Bb *);
}

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline bool Has(BattleUnit **u, int i)
{
    bool r = At(u, i) != 0;
    return r;
}

inline bool Bt(const int (*f)[3], int i, int n)
{
    int w, k;
    Flag_Split(n, &w, &k);
    return (f[i][w] & (1 << k)) != 0;
}

inline bool Any(BattleUnit *u)
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (Bt((const int (*)[3])u->effects, i, 0x18))
            n++;
    return n > 0;
}

extern "C" void Battle_ApplySkillHit(Battle *battle, BattleUnit *battleUnit)
{
    BattleUnitView *view = (BattleUnitView *)battleUnit;
    R r;
    view->Rd(&r);
    BattleUnit *u = r.source;
    int id = u->skill;
    Rq rq;
    rq.a = (*(A *)&u->params);
    rq.b = (*(Bb *)&u->supportPreview);
    int kind = -1, sub = -1;
    int mode = u->pending;
    switch (mode) {
    case 1:
        kind = SkillData_Get0A(id);
        sub = SkillData_Get0C(id);
        break;
    case 2:
        Action_GetTargets(&rq.b.v[0], &kind, &sub);
        break;
    }
    BattleUnit *t = 0;
    switch (kind) {
    case 0:
        t = u;
        break;
    case 1:
        t = u->foe;
        break;
    case 2:
        t = u;
        break;
    }
    if (!t)
        return;
    for (int i = 0; i < 4; i++) {
        if (!Has(battle->units, i))
            continue;
        BattleUnit *g = 0;
        bool done = false;
        if (sub == 0) {
            g = BattleUnit_GetMasterOrServant(t, 0);
            if (kind == 2 && i == 0)
                t = u->foe;
            else
                done = true;
        } else if (sub == 1) {
            g = BattleUnit_GetMasterOrServant(t, 1);
            if (kind == 2 && i == 0)
                t = u->foe;
            else
                done = true;
        } else if (sub == 2) {
            if (i == 0 || i == 2)
                g = BattleUnit_GetMasterOrServant(t, 0);
            else if (i == 1 || i == 3) {
                g = BattleUnit_GetMasterOrServant(t, 1);
                if (kind == 2 && i == 1)
                    t = u->foe;
                else
                    done = true;
            }
        } else {
            if (i == 0)
                g = BattleUnit_GetMasterOrServant(t, 0);
            else if (i == 1) {
                g = BattleUnit_GetMasterOrServant(t, 1);
                t = u->foe;
            } else if (i == 2)
                g = BattleUnit_GetMasterOrServant(t, 0);
            else if (i == 3) {
                g = BattleUnit_GetMasterOrServant(t, 1);
                done = true;
            }
        }
        if (g) {
            if (Any(g)) {
                rq.b.preview = 1;
                rq.a.preview = 1;
            }
            if (mode == 1)
                BattleUnit_ApplySkill(u, g, r, &rq.a);
            else {
                R x, y;
                R *px = &x, *py = &y;
                BattleUnit_ApplySupport(u, g, r, &rq.b);
            }
        }
        if (done)
            break;
    }
}
