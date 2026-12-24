#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" {

inline int Cc(BattleHud *d, int i)
{
    HudSlot *p = d->logSlots;
    return p[i].d;
}

inline int C0(BattleHud *d, int i)
{
    HudSlot *p = d->logSlots;
    return p[i].a;
}

extern unsigned char g_FoeSkill10Used;
extern int g_LayoutHidden;
extern void *g_Sound;
void BattleUnit_TickEffects(BattleUnit *, void *);
void BattleUnit_EndTurn(BattleUnit *);
int Chara_GetHp(Actor *);
BattleHud *Battle_GetHud(void);
void Layout_SetFlags(void *, int);
int Battle_CheckDown(Battle *, void *);
int Battle_IsAutoBattle(void);
int Battle_IsKind2FPair(void);
void *EffectSystem_Create(int, int);
void Sound_PlaySeIndex(void *, int, bool, void *, int, int);
int Battle_HasSupportAction(Battle *);
void Battle_StartSupportAction(Battle *);
int Battle_HasExtraSkillAt(Battle *, int);
void Battle_StartExtraSkill(Battle *);

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

int Battle_NextAction(Battle *battle)
{
    int res = 0;
    battle->actionIdx++;
    battle->actionCount++;
    int next = 0;
    if (battle->actionIdx >= 6) {
        res = next = 1;
        battle->turn++;
        g_FoeSkill10Used = 0;
    }
    for (int i = 0; i < 2; i++) {
        BattleUnit *u = At(battle->units, i);
        if (u) {
            BattleUnit_TickEffects(u, 0);
            if (next)
                BattleUnit_EndTurn(u);
            u->hitCount = 0;
            u->damageTotal = 0;
            u->hitFlags = 0;
            battle->side[i].startHp = Chara_GetHp(u->actor);
        } else
            battle->side[i].startHp = 0;
        BattleHud *d = Battle_GetHud();
        if (d) {
            if (next) {
                d->logSlots[i].b = -1;
                d->logSlots[i].a = -1;
                d->logSlots[i].c = 0;
                d->logSlots[i].d = -1;
                d->logSlots[i].e = 0;
                Layout_SetFlags(&d->helpLayout, g_LayoutHidden);
            } else
                d->logSlots[i].e = 0;
        }
    }
    if (Battle_CheckDown(battle, 0))
        battle->resultFlags |= 1;
    if (next && battle->turnLimit > 0 && battle->turn >= battle->turnLimit) {
        if (Battle_IsAutoBattle() && !Battle_IsKind2FPair())
            battle->resultFlags |= 2;
        else {
            battle->resultFlags |= 2;
            EffectSystem_Create(0x22C3000, 1);
            Play(0x35, 0);
        }
    }
    battle->stateFlags = 0;
    if (!next && Battle_HasSupportAction(battle)) {
        battle->stateFlags |= 8;
        Battle_StartSupportAction(battle);
    } else if (!next && Battle_HasExtraSkillAt(battle, battle->actionIdx)) {
        battle->stateFlags |= 0x100;
        Battle_StartExtraSkill(battle);
    } else
        battle->stateFlags |= 1;
    battle->betweenActions = 0;
    if (next) {
        for (int i = 0; i < 2; i++) {
            BattleHud *d = battle->hud;
            if (Cc((BattleHud *)battle->hud, i) != -1 && C0((BattleHud *)battle->hud, i) != -1) {
                d->logSlots[i].b = -1;
                d->logSlots[i].c = 0;
                d->logSlots[i].d = 2;
            }
            for (int j = 0; j < 6; j++) {
                battle->side[i].lastCmds[j] = battle->side[i].cmd[j];
                battle->side[i].prevSkillUsed[j] = battle->side[i].skillUsed[j];
            }
        }
    }
    return res;
}
}
