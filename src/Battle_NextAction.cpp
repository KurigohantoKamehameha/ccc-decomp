#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" {

inline int Cc(BattleHud *d, int i) { HudSlot *p = d->f898; return p[i].d; }
inline int C0(BattleHud *d, int i) { HudSlot *p = d->f898; return p[i].a; }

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
            u->f1250 = 0;
            u->f1254 = 0;
            b->side[i].fF4 = Chara_GetHp(u->actor);
        } else
            b->side[i].fF4 = 0;
        BattleHud *d = Battle_GetHud();
        if (d) {
            if (next) {
                d->f898[i].b = -1;
                d->f898[i].a = -1;
                d->f898[i].c = 0;
                d->f898[i].d = -1;
                d->f898[i].e = 0;
                Layout_SetFlags(&d->l480, g_LayoutHidden);
            } else
                d->f898[i].e = 0;
        }
    }
    if (Battle_CheckDown(b, 0))
        b->fF0 |= 1;
    if (next && b->fBC > 0 && b->turn >= b->fBC) {
        if (Battle_IsAutoBattle() && !Battle_IsKind2FPair())
            b->fF0 |= 2;
        else {
            b->fF0 |= 2;
            EffectSystem_Create(0x22C3000, 1);
            Play(0x35, 0);
        }
    }
    b->f32C = 0;
    if (!next && Battle_HasSupportAction(b)) {
        b->f32C |= 8;
        Battle_StartSupportAction(b);
    } else if (!next && Battle_HasExtraSkillAt(b, b->actionIdx)) {
        b->f32C |= 0x100;
        Battle_StartExtraSkill(b);
    } else
        b->f32C |= 1;
    b->f359 = 0;
    if (next) {
        for (int i = 0; i < 2; i++) {
            BattleHud *d = b->hud;
            if (Cc((BattleHud *)b->hud, i) != -1 && C0((BattleHud *)b->hud, i) != -1) {
                d->f898[i].b = -1;
                d->f898[i].c = 0;
                d->f898[i].d = 2;
            }
            for (int j = 0; j < 6; j++) {
                b->side[i].f18[j] = b->side[i].cmd[j];
                b->side[i].fC7[j] = b->side[i].fC1[j];
            }
        }
    }
    return res;
}
}
