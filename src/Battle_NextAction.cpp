#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" {

inline int Cc(BattleHud *d, int i) { HudSlot *p = d->logSlots; return p[i].d; }
inline int C0(BattleHud *d, int i) { HudSlot *p = d->logSlots; return p[i].a; }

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
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
int Battle_NextAction(Battle *b)
{
    int res = 0;
    b->actionIdx++;
    b->fC4++;
    int next = 0;
    if (b->actionIdx >= 6) {
        res = next = 1;
        b->turn++;
        g_FoeSkill10Used = 0;
    }
    for (int i = 0; i < 2; i++) {
        BattleUnit *u = At(b->units, i);
        if (u) {
            BattleUnit_TickEffects(u, 0);
            if (next)
                BattleUnit_EndTurn(u);
            u->f124C = 0;
            u->damageTotal = 0;
            u->hitFlags = 0;
            b->side[i].startHp = Chara_GetHp(u->actor);
        } else
            b->side[i].startHp = 0;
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
    if (Battle_CheckDown(b, 0))
        b->fF0 |= 1;
    if (next && b->turnLimit > 0 && b->turn >= b->turnLimit) {
        if (Battle_IsAutoBattle() && !Battle_IsKind2FPair())
            b->fF0 |= 2;
        else {
            b->fF0 |= 2;
            EffectSystem_Create(0x22C3000, 1);
            Play(0x35, 0);
        }
    }
    b->stateFlags = 0;
    if (!next && Battle_HasSupportAction(b)) {
        b->stateFlags |= 8;
        Battle_StartSupportAction(b);
    } else if (!next && Battle_HasExtraSkillAt(b, b->actionIdx)) {
        b->stateFlags |= 0x100;
        Battle_StartExtraSkill(b);
    } else
        b->stateFlags |= 1;
    b->f359 = 0;
    if (next) {
        for (int i = 0; i < 2; i++) {
            BattleHud *d = b->hud;
            if (Cc((BattleHud *)b->hud, i) != -1 && C0((BattleHud *)b->hud, i) != -1) {
                d->logSlots[i].b = -1;
                d->logSlots[i].c = 0;
                d->logSlots[i].d = 2;
            }
            for (int j = 0; j < 6; j++) {
                b->side[i].f18[j] = b->side[i].cmd[j];
                b->side[i].prevSkillUsed[j] = b->side[i].skillUsed[j];
            }
        }
    }
    return res;
}
}
