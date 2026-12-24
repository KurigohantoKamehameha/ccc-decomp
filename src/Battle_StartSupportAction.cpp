#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" {

struct In {
    int v[4];

    int Part() const
    {
        int r = -1;
        if (v[1] >= 0 && v[2] >= 0)
            r = 0x1F400CE;
        else if (v[3] >= 0)
            r = 0x1F400CA;
        return r;
    }
};

struct BattleHudView : BattleHud {
    int *Bp() { return &helpFrame; }

    inline int Cc(int i)
    {
        HudSlot *p = logSlots;
        return p[i].d;
    }
};

extern char s_skl_name_pc[1], s_skl_name_enm[1];
void BattleUnit_Show(BattleUnit *, int, int, void *);
void Battle_PlaceSupportUnit(Battle *, int);
void Battle_ClearExtraSkillAt(Battle *, int);
void Var_CountItemUse(int);
void Var_AddClamp(int, int, void *, int);
void Battle_StartSupport(Battle *, int, In *);
int SkillData_Get1A(int);
void Battle_SetChain(Battle *, void *);
void BattleUnit_Hold(BattleUnit *, int, int, void *);
void HudHelp_Set(int *, int, int, int);
void Layout_ShowPartNamed(void *, char *, bool);
void Layout_SetPartNamed(void *, char *, int);

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

struct Act {
    int v[4];

    int Part() const
    {
        if (v[1] >= 0 && v[2] >= 0)
            return 0x1F400CE;
        if (v[3] >= 0)
            return 0x1F400CA;
        return -1;
    }

    int Part2()
    {
        Act *p = this;
        int r = -1;
        if (p->v[1] >= 0 && p->v[2] >= 0)
            r = 0x1F400CE;
        else if (p->v[3] >= 0)
            r = 0x1F400CA;
        return r;
    }
};

inline int Part(Act a)
{
    Act *p = &a;
    int r = -1;
    if (p->v[1] >= 0 && p->v[2] >= 0)
        r = 0x1F400CE;
    else if (p->v[3] >= 0)
        r = 0x1F400CA;
    return r;
}

inline In Id(In a)
{
    return a;
}

struct A {
    int k;
    int v1, v2, v3;
};

inline A GA(Battle *b, int i)
{
    return *(A *)(In *)&b->side[i].supportKind;
}

inline bool On(Battle *b)
{
    return (b->stateFlags & 8) != 0;
}

inline Act Get(Battle *b, int i)
{
    Act a = *(Act *)(In *)&b->side[i].supportKind;
    return a;
}

void Battle_StartSupportAction(Battle *battle)
{
    for (int i = 0; i < 4; i++) {
        BattleUnit *u = At(battle->units, i);
        if (u) {
            if (i == 0)
                BattleUnit_Show(u, 1, 4, 0);
            if (i >= 2 && i < 4)
                Battle_PlaceSupportUnit(battle, i);
            u->hitCount = 0;
            u->damageTotal = 0;
            u->hitFlags = 0;
        }
    }
    BattleUnit *m, *n2;
    for (int i = 0; i < 2; i++) {
        m = At(battle->units, i);
        BattleUnit *n = m->master;
        if (n) {
            int id = n->side;
            int other = i == 0;
            if (battle->side[i].supportAction == battle->actionIdx) {
                int done = 0;
                if (i == 1)
                    Battle_ClearExtraSkillAt(battle, battle->actionIdx);
                int c = battle->side[i].supportKind;
                if (c >= 0 && c < 2) {
                    if (c == 0 && i == 0)
                        Var_CountItemUse(1);
                    else if (c == 1 && i == 0)
                        Var_AddClamp(0x51, 1, 0, 0x98967F);
                    Battle_StartSupport(battle, id, (In *)&battle->side[i].supportKind);
                    if (battle->side[i].supportKind == 1 && SkillData_Get1A(battle->side[i].supportSkill)) {
                        BattleHudView *h = ((BattleHudView *)battle->hud);
                        if (h->Cc(other) != -1) {
                            h->logSlots[other].b = (-1);
                            h->logSlots[other].c = 0;
                            h->logSlots[other].d = 2;
                            Battle_SetChain(battle, 0);
                            battle->winFlags = 0;
                            battle->side[other].chainPos = 0;
                            battle->side[other].chainCount = 0;
                            battle->judgeResult = -1;
                        }
                    }
                    done = 1;
                    battle->side[i].supportKind = -1;
                }
                if (done) {
                    BattleUnit_Hold(At(battle->units, id), -1, 3, 0);
                    battle->supportSide = i;
                    break;
                }
            }
        }
    }
    BattleHudView *h = ((BattleHudView *)battle->hud);
    if (h && h->helpFrame < 0) {
        if (On(battle)) {
            int i = battle->supportSide;
            int part = -1;
            const A &q = GA(battle, i);
            if (q.v1 >= 0 && q.v2 >= 0)
                part = 0x1F400CE;
            else if (q.v3 >= 0)
                part = 0x1F400CA;
            if (i != -1 && part != -1) {
                int kind = 3;
                HudHelp_Set(&h->helpFrame, kind, i, part);
                if (i == 0) {
                    Layout_ShowPartNamed(&((BattleHudView *)battle->hud)->helpLayout, s_skl_name_pc, 1);
                    Layout_ShowPartNamed(&((BattleHudView *)battle->hud)->helpLayout, s_skl_name_enm, 0);
                    Layout_SetPartNamed(&((BattleHudView *)battle->hud)->helpLayout, s_skl_name_pc,
                        ((BattleHudView *)battle->hud)->helpPart);
                } else if (i == 1) {
                    Layout_ShowPartNamed(&((BattleHudView *)battle->hud)->helpLayout, s_skl_name_enm, 1);
                    Layout_ShowPartNamed(&((BattleHudView *)battle->hud)->helpLayout, s_skl_name_pc, 0);
                    Layout_SetPartNamed(&((BattleHudView *)battle->hud)->helpLayout, s_skl_name_enm,
                        ((BattleHudView *)battle->hud)->helpPart);
                }
            }
        }
    }
}
}
