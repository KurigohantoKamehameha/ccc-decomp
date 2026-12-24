#define BATTLE_UNIT_ARRAY
#include "game/battle.h"
#include "game/battle_hud.h"
#include "game/rng.h"

struct Turns {
    HudTurn v[2];

    int At(int i) const
    {
        if (i < 0 || (unsigned int)i >= 2)
            return 0;
        return v[i].id;
    }
};

struct BattleHudView : BattleHud {
    const HudSlot &Ge(int i) const { return logSlots[i]; }

    int Gv(int i) const
    {
        if (i < 0 || (unsigned int)i >= 2)
            return 0;
        const HudTurn &p = logTurns[i];
        return p.id;
    }

    int Gw(int i) const { return ((const Turns *)logTurns)->At(i); }

    int Gx(int i) const { return i < 0 || (unsigned int)i >= 2 ? 0 : logTurns[i].id; }

    void St(int i, int s)
    {
        logTurns[i].id = s;
        logTurns[i].state = 0;
        logTurns[i].time = 0;
    }

    void Hit(int i)
    {
        logSlots[i].b = -1;
        logSlots[i].c = 0;
        logSlots[i].d = 2;
    }

    void One(int a, int b, int c)
    {
        logLevel = a;
        logFrame = b;
        logId = c;
    }
};

inline bool Bt(unsigned int v, unsigned int b)
{
    return (v & b) != 0;
}

extern "C" int rand(void);
extern "C" {
extern void *g_Camera;
extern void *g_Sound;
int Sound_PlaySeIndex(void *, int, bool, int, int, int);
void GameCamera_SetMode(void *, int, int);
void GameCamera_StartKeyShot(void *, int);
int Battle_GetActionTime(int, int);
void Battle_SelectUnitAction(Battle *, int, int, int);
void Battle_SetChain(Battle *, int);
void BattleUnit_StartAction(BattleUnit *, int);
int Battle_IsUnitUp(Battle *, int, int);
int BattleAction_IsBreak(int);
int BattleAction_IsGuard(int);
int Battle_GetChain(Battle *);
void BattleHud_ShowEven(void *);
int BattleAction_IsSkill(int);
void BattleUnit_ClearHits(BattleUnit *);
int BattleCmd_IsAttack(void *);
int BattleCmd_IsBreak(void *);
int BattleCmd_IsGuard(void *);
int BattleCmd_IsSkill(void *);
int Battle_JudgeSkills(Battle *, void **, int, unsigned char *);
int Battle_JudgeCmds(Battle *, void **);
int Battle_GetUnitActionForCmd(Battle *, int, void *, int);
void BattleUnit_UpdateScript(BattleUnit *);
void BattleUnit_Update(BattleUnit *);
void Battle_StartActions(Battle *);
}

struct Hv {
    BattleHudView *v[256];
};

struct Hw {
    BattleHudView *h;
};

inline void St(Battle *s, int i, int v)
{
    BattleHudView *h = ((BattleHudView *)s->hud);
    h->logTurns[i].id = v;
    h->logTurns[i].state = 0;
    h->logTurns[i].time = 0;
}

inline unsigned char Lk(const BattleSide *q, int i, int t)
{
    return q[i].paralyzed[t];
}

inline void SetT(Battle *s, int i, int a, int b, int c)
{
    s->logRequests[i].kind = a;
    s->logRequests[i].chain = b;
    s->logRequests[i].chainIndex = c;
}

inline void Se2(int n, bool c)
{
    Sound_PlaySeIndex(g_Sound, n, c, 0, 0x7F, 0x40);
}

inline void Se(int n)
{
    Se2(n, 1);
}

inline void Draw(Battle *s)
{
    for (int j = 0; j < 2; j++) {
        s->helpKinds[j] = 0xF;
        s->unitFlags[j] |= 0x20;
        s->unitFlags[j] |= 0x100;
    }
    GameCamera_SetMode(g_Camera, 0xE, 0);
}

inline void Miss(Battle *s)
{
    for (int j = 0; j < 2; j++) {
        s->helpKinds[j] = 0xF;
        s->unitFlags[j] |= 0x400;
    }
    GameCamera_SetMode(g_Camera, 0xE, 0);
}

inline int L39(BattleUnitArray &l, int i)
{
    BattleUnit *u = l.At(i);
    return u->actionTimes;
}

inline int PI(Battle *s, BattleUnitArray &l, int i)
{
    return Battle_GetActionTime(s->side[i].action, L39(l, i));
}

inline void Dn(Battle *s, bool *done, int i, int v)
{
    done[i] = 1;
    {
        BattleHudView *h = ((Hv *)s)->v[0xF8];
        h->logTurns[i].id = v;
        h->logTurns[i].state = 0;
        h->logTurns[i].time = 0;
    }
    Se(0x72);
}

inline BattleUnit *Gr(BattleUnit **u, int i)
{
    return u[i];
}

inline BattleUnit *Gv(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline BattleUnit *Gw(BattleUnitArray &l, int i)
{
    return l.u[i];
}

inline BattleUnit *Gx(BattleUnitArray *l, int i)
{
    return l->At(i);
}

extern "C" void Battle_ResolveAction(Battle *battle)
{
    bool b4 = (battle->timeFlags & 4) != 0, b8 = (battle->timeFlags & 8) != 0, b10 = (battle->timeFlags & 0x10) != 0,
         b20 = (battle->timeFlags & 0x20) != 0;
    battle->timeFlags = 0;
    if (b8)
        battle->timeFlags |= 8;
    if (b10)
        battle->timeFlags |= 0x10;
    if (b20)
        battle->timeFlags |= 0x20;
    battle->extraAttacker = -1;
    int best = -1;
    if (battle->actionIdx == 0 && Gr(battle->units.u, 0))
        GameCamera_StartKeyShot(g_Camera, Gr(battle->units.u, 0)->kind);
    if (!b4) {
        if (battle->actionIdx == 0)
            ((BattleHudView *)battle->hud)->One(1, 0, 0);
        else
            ((BattleHudView *)battle->hud)->One(battle->actionIdx + 1, 0, 0);
    }
    for (int i = 0; i < 2; i++) {
        BattleUnit *u = battle->units.At(i);
        if (u) {
            BattleUnit_ClearHits(u);
            u->reactFlags = 0;
            u->condFlags = 0;
        }
        battle->side[i].acting = 0;
        battle->unitFlags[i] = 0;
        battle->helpKinds[i] = 0;
    }
    bool done[2];
    unsigned char any = 0;
    for (int i = 0; i < 2; i++) {
        done[i] = 0;
        BattleUnit *u = battle->units.At(i);
        if (!u)
            continue;
        void *c = (void *)battle->side[i].cmd[battle->actionIdx];
        if (u->stunTurns > 0)
            Dn(battle, done, i, 2);
        else if (Bt(u->statusMask, 2) && BattleCmd_IsAttack(c))
            Dn(battle, done, i, 3);
        else if ((u->statusMask & 1) && BattleCmd_IsBreak(c))
            Dn(battle, done, i, 3);
        else if (Bt(u->statusMask, 4) && BattleCmd_IsGuard(c))
            Dn(battle, done, i, 3);
        else if (Bt(u->statusMask, 8) && BattleCmd_IsSkill(c))
            Dn(battle, done, i, 3);
        else if (Bt(u->ailmentFlags, 8) && Lk(battle->side, i, battle->actionIdx))
            Dn(battle, done, i, 4);
        if (done[i]) {
            any = 1;
            BattleUnit_StartAction(u, 0);
            if (i == 0 && (battle->winFlags & 1)) {
                Battle_SetChain(battle, 0);
                battle->winFlags &= ~1;
            } else if (i == 1 && (battle->winFlags & 2)) {
                Battle_SetChain(battle, 0);
                battle->winFlags &= ~2;
            }
            if (((BattleHudView *)battle->hud)->Ge(i).d != -1 && ((BattleHudView *)battle->hud)->Ge(i).a != -1)
                ((BattleHudView *)battle->hud)->Hit(i);
        }
    }
    if (any) {
        if (done[0] && done[1]) {
            best = 2;
            battle->unitFlags[0] |= 2;
            battle->unitFlags[1] |= 2;
        } else
            for (int i = 0; i < 2; i++) {
                int o = i == 0;
                if (!done[i]) {
                    int id;
                    if (i == 0 && (battle->winFlags & 1)) {
                        Battle_SelectUnitAction(battle, 0, 0, 0);
                        best = 0;
                        id = battle->side[i].action;
                    } else if (i == 1 && (battle->winFlags & 2)) {
                        Battle_SelectUnitAction(battle, 1, 0, 0);
                        best = 1;
                        id = battle->side[i].action;
                    } else {
                        void *cs[2];
                        cs[i] = (void *)battle->side[i].cmd[battle->actionIdx];
                        cs[o] = 0;
                        unsigned char t = 0;
                        int r = Battle_JudgeSkills(battle, cs, battle->actionIdx - 1, &t);
                        if (r == -1)
                            r = Battle_JudgeCmds(battle, cs);
                        if (r != -1) {
                            Battle_SelectUnitAction(battle, i, 0, 1);
                            best = r;
                            id = battle->side[i].action;
                        } else {
                            best = -1;
                            Miss(battle);
                            id = battle->side[i].action;
                        }
                    }
                    if (id == 8) {
                        battle->unitFlags[o] |= 0x400;
                        Draw(battle);
                    }
                }
            }
    } else if ((battle->winFlags & 1) || (battle->winFlags & 2)) {
        int w = 1;
        if (battle->winFlags & 1)
            w = 0;
        {
            int z = 0;
            Battle_SelectUnitAction(battle, w, z, 0);
        }
        best = w != 0;
    } else {
        unsigned char q = 0;
        if ((battle->winFlags & 4) || (battle->winFlags & 8))
            q = 1;
        else
            Battle_SetChain(battle, 0);
        int ids[2];
        ids[1] = ids[0] = -1;
        unsigned char ok = 1;
        for (int i = 0; i < 2; i++) {
            int r = Battle_GetChain(battle);
            BattleUnit *u = battle->units.At(i);
            if (q) {
                battle->chain = 0;
                r = battle->chain;
                int x = -1;
                if (u)
                    x = u->state;
                if (x != 4 && x != 0xC && x != 0xD)
                    r = 1;
            }
            ids[i] = battle->side[i].action =
                Battle_GetUnitActionForCmd(battle, i, (void *)battle->side[i].cmd[battle->actionIdx], r);
            if (!Battle_IsUnitUp(battle, i, battle->actionIdx)) {
                battle->unitFlags[i] |= 2;
                if (ok)
                    ok = 0;
            }
        }
        int r = battle->judgeResult;
        if (ok) {
            if (r == -1) {
                void *cs[2];
                cs[0] = (void *)battle->side[0].cmd[battle->actionIdx];
                cs[1] = (void *)battle->side[1].cmd[battle->actionIdx];
                unsigned char t = 0;
                r = Battle_JudgeSkills(battle, cs, battle->actionIdx - 1, &t);
                if (r == -1)
                    r = Battle_JudgeCmds(battle, cs);
            }
        } else
            r = (battle->unitFlags[0] & 2) != 0;
        int same = 0;
        best = r;
        if (r == -1)
            Miss(battle);
        else if (r == 2) {
            if (ids[0] == 8 && ids[1] == 8) {
                for (int j = 0; j < 2; j++) {
                    battle->helpKinds[j] = 0xF;
                    battle->unitFlags[j] |= 0x20;
                }
                GameCamera_SetMode(g_Camera, 0xE, 0);
                BattleHud_ShowEven(((BattleHudView *)battle->hud));
            }
            if (ids[0] == 8 || ids[1] == 8) {
                for (int j = 0; j < 2; j++)
                    battle->unitFlags[j] |= 8;
            } else {
                Rng g;
                int p = g.Next() % 100 + 1;
                int th = 0x32;
                if (BattleAction_IsBreak(ids[0]) && BattleAction_IsBreak(ids[1]))
                    th = 0x14;
                else if (BattleAction_IsGuard(ids[0]) && BattleAction_IsGuard(ids[1]))
                    th = 0x21;
                if (th >= p)
                    same = 1;
                for (int i = 0; i < 2; i++) {
                    int o = i == 0;
                    int a = PI(battle, battle->units, i), b = PI(battle, battle->units, o);
                    if (b < a)
                        battle->helpKinds[o] = a - b;
                    if (same)
                        battle->unitFlags[i] |= 8;
                    else {
                        {
                            BattleUnit *u = battle->units.At(i);
                            u->condFlags |= 0x10;
                        }
                        battle->unitFlags[i] |= 0x10;
                    }
                }
            }
        } else if (r == 3) {
            {
                BattleUnitArray &l = battle->units;
                l.u[0]->condFlags |= 0x10;
            }
            BattleUnit_StartAction(Gr(battle->units.u, 0), 0);
            BattleUnit_UpdateScript(Gr(battle->units.u, 0));
            BattleUnit_Update(Gr(battle->units.u, 0));
            if (ids[1] == 8)
                BattleUnit_StartAction(Gr(battle->units.u, 1), 8);
            else {
                BattleUnit_StartAction(Gr(battle->units.u, 1), 0);
                battle->unitFlags[1] |= 0x80;
            }
        } else if (r == 5) {
            {
                BattleUnitArray &l = battle->units;
                l.u[0]->condFlags |= 0x10;
            }
            BattleUnit_StartAction(Gr(battle->units.u, 0), 0);
            BattleUnit_UpdateScript(Gr(battle->units.u, 0));
            BattleUnit_Update(Gr(battle->units.u, 0));
            if (ids[1] != 8) {
                BattleUnit_StartAction(Gr(battle->units.u, 1), 0);
                battle->unitFlags[1] |= 2;
                battle->unitFlags[1] |= 4;
            }
        } else if (r == 4) {
            {
                BattleUnitArray &l = battle->units;
                l.u[1]->condFlags |= 0x10;
            }
            BattleUnit_StartAction(Gr(battle->units.u, 1), 0);
            BattleUnit_UpdateScript(Gr(battle->units.u, 1));
            BattleUnit_Update(Gr(battle->units.u, 1));
            if (ids[0] == 8)
                BattleUnit_StartAction(Gr(battle->units.u, 0), 8);
            else {
                BattleUnit_StartAction(Gr(battle->units.u, 0), 0);
                battle->unitFlags[0] |= 0x80;
            }
        } else if (r == 6) {
            {
                BattleUnitArray &l = battle->units;
                l.u[1]->condFlags |= 0x10;
            }
            BattleUnit_StartAction(Gr(battle->units.u, 1), 0);
            BattleUnit_UpdateScript(Gr(battle->units.u, 1));
            BattleUnit_Update(Gr(battle->units.u, 1));
            if (ids[0] != 8) {
                BattleUnit_StartAction(Gr(battle->units.u, 0), 0);
                battle->unitFlags[0] |= 2;
                battle->unitFlags[0] |= 4;
            }
        } else if (r == 7) {
            battle->unitFlags[0] |= 0x200;
            {
                BattleUnitArray &l = battle->units;
                l.u[1]->condFlags |= 0x10;
            }
            battle->helpKinds[0] = Battle_GetActionTime(battle->side[1].action, Gr(battle->units.u, 1)->actionTimes);
        } else if (r == 8) {
            battle->unitFlags[1] |= 0x200;
            {
                BattleUnitArray &l = battle->units;
                l.u[0]->condFlags |= 0x10;
            }
            battle->helpKinds[1] = Battle_GetActionTime(battle->side[0].action, Gr(battle->units.u, 0)->actionTimes);
        } else if (r == 9) {
            battle->unitFlags[0] |= 0x200;
            {
                BattleUnitArray &l = battle->units;
                l.u[1]->condFlags |= 0x10;
            }
            battle->helpKinds[0] = 0x270F;
        } else if (r == 10) {
            battle->unitFlags[1] |= 0x200;
            {
                BattleUnitArray &l = battle->units;
                l.u[0]->condFlags |= 0x10;
            }
            battle->helpKinds[1] = 0x270F;
        } else if (r == 11) {
            battle->unitFlags[0] |= 0x200;
            {
                BattleUnitArray &l = battle->units;
                l.u[1]->condFlags |= 0x10;
            }
            battle->helpKinds[0] = 0x270F;
        } else if (r == 12) {
            battle->unitFlags[1] |= 0x200;
            {
                BattleUnitArray &l = battle->units;
                l.u[0]->condFlags |= 0x10;
            }
            battle->helpKinds[1] = 0x270F;
        } else
            for (int i = 0; i < 2; i++) {
                if (battle->unitFlags[i] & 2)
                    continue;
                if (BattleAction_IsSkill(ids[i])) {
                    battle->unitFlags[i] |= 2;
                    continue;
                }
                if (ids[i] == 0x1F || ids[i] == 0x20) {
                    battle->unitFlags[i] |= 2;
                    continue;
                }
                int o = i == 0;
                if (ok) {
                    if (ids[i] == 8 || ids[o] == 8) {
                        if (ids[i] == 8 && i == r) {
                            if ((battle->unitFlags[o] & 2) || ids[o] == -1 || BattleAction_IsSkill(ids[o]) ||
                                ids[o] == 0x1F || ids[o] == 0x20)
                                Draw(battle);
                            else {
                                battle->unitFlags[i] |= 0x20;
                                battle->helpKinds[i] = PI(battle, battle->units, o) + 9;
                            }
                        } else if (ids[o] == 8 && i != r) {
                            {
                                BattleUnit *u = battle->units.At(i);
                                u->condFlags |= 0x10;
                            }
                            {
                                BattleUnit *u = battle->units.At(i);
                                u->condFlags |= 0x80;
                            }
                        }
                    } else if (r == 0 || r == 1) {
                        if (i != r) {
                            int a = PI(battle, battle->units, i), b = PI(battle, battle->units, o);
                            int x = 0;
                            if (b >= a)
                                x = (int)((b + b - a) * 0.5f);
                            battle->helpKinds[i] = x;
                        }
                    }
                } else if (ids[i] == -1 || ids[o] == -1) {
                    if (ids[i] == 8 && ids[o] == -1)
                        Draw(battle);
                    else if (ids[i] == -1) {
                        battle->unitFlags[i] |= 2;
                        battle->unitFlags[i] |= 4;
                    }
                }
                int w = 0;
                if (i == r)
                    w = 1;
                if (w) {
                    BattleUnit *u = battle->units.At(i);
                    u->condFlags |= 0x10;
                }
            }
        if (q)
            Battle_SetChain(battle, 0);
    }
    battle->stateFlags &= ~1;
    int hit = 0;
    for (int i = 0; i < 2; i++) {
        int o = i == 0;
        if (best == i && !(battle->unitFlags[i] & 0x100)) {
            int n = battle->side[i].chainCount % 6 + 1;
            battle->side[i].chainPos = n;
            int k = n - 1;
            if (n == 1) {
                SetT(battle, i, 1, n, -1);
                hit = 1;
                if (((BattleHudView *)battle->hud)->Ge(o).d != -1 && ((BattleHudView *)battle->hud)->Ge(o).a != -1)
                    SetT(battle, o, 3, -1, -1);
            } else if (n >= 2) {
                battle->logRequests[i].kind = 2;
                battle->logRequests[i].chain = n;
                hit = 1;
                battle->logRequests[i].chainIndex = k;
            }
            battle->side[i].skillUsed[battle->actionIdx] = 1;
            battle->side[i].chainCount++;
        } else {
            bool w = 0;
            if (best == i)
                if (battle->unitFlags[i] & 0x100)
                    w = 1;
            battle->side[i].skillUsed[battle->actionIdx] = w;
            battle->side[i].chainPos = 0;
            battle->side[i].chainCount = 0;
        }
        if (((Hv *)battle)->v[0xF8]->Gw(i) == -1) {
            if ((battle->unitFlags[i] & 2) && BattleCmd_IsSkill((void *)battle->side[i].cmd[battle->actionIdx])) {
                St(battle, i, 0);
                Se(0x72);
            }
            if (!battle->side[i].cmd[battle->actionIdx])
                St(battle, i, 1);
        }
    }
    if (!hit)
        for (int i = 0; i < 2; i++) {
            if (((BattleHudView *)battle->hud)->Ge(i).d != -1 && ((BattleHudView *)battle->hud)->Ge(i).a != -1) {
                if ((battle->side[0].action == 8 && battle->side[1].action != 0) || (best >= 3 && best < 7))
                    ((BattleHudView *)battle->hud)->Hit(i);
                else
                    SetT(battle, i, 3, -1, -1);
            }
        }
    if (best == 0) {
        battle->side[0].results[battle->actionIdx] = 2;
        battle->side[1].results[battle->actionIdx] = 1;
    } else if (best == 1) {
        battle->side[0].results[battle->actionIdx] = 1;
        battle->side[1].results[battle->actionIdx] = 2;
        battle->perfectFlags &= ~1;
    } else if (best == 2) {
        battle->side[0].results[battle->actionIdx] = 0;
        battle->side[1].results[battle->actionIdx] = 0;
        battle->perfectFlags &= ~1;
    } else if (best == 3) {
        battle->side[0].results[battle->actionIdx] = 2;
        battle->side[1].results[battle->actionIdx] = 2;
    } else if (best == 4) {
        battle->side[0].results[battle->actionIdx] = 2;
        battle->side[1].results[battle->actionIdx] = 2;
    } else if (best == 5) {
        battle->side[0].results[battle->actionIdx] = 2;
        battle->side[1].results[battle->actionIdx] = 1;
    } else if (best == 6) {
        battle->side[0].results[battle->actionIdx] = 1;
        battle->side[1].results[battle->actionIdx] = 2;
        battle->perfectFlags &= ~1;
    } else {
        battle->side[0].results[battle->actionIdx] = 0;
        battle->side[1].results[battle->actionIdx] = 0;
    }
    battle->actions[battle->actionIdx] = best;
    battle->stateFlags |= 2;
    Battle_StartActions(battle);
    battle->judgeResult = -1;
}
