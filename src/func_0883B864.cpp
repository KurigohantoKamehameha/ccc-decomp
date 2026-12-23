#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" {

inline int Cc(BattleHud *d, int i) { HudSlot *p = d->f898; return p[i].d; }
inline int C0(BattleHud *d, int i) { HudSlot *p = d->f898; return p[i].a; }

extern unsigned char D_08A28460;
extern int g_LayoutHidden;
extern void *g_Sound;
void func_0886CBCC(BattleUnit *, void *);
void func_08841500(BattleUnit *);
int Chara_GetHp(Actor *);
BattleHud *func_0884C694(void);
void Layout_SetFlags(void *, int);
int func_0884F118(Battle *, void *);
int func_0884BA5C(void);
int func_0884BAA8(void);
void *EffectSystem_Create(int, int);
void Sound_PlaySeIndex(void *, int, bool, void *, int, int);
int Battle_HasSupportAction(Battle *);
void func_0883B434(Battle *);
int func_0884DFA4(Battle *, int);
void func_08838DA4(Battle *);
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
int func_0883B864(Battle *b)
{
    int res = 0;
    b->actionIdx++;
    b->fC4++;
    int next = 0;
    if (b->actionIdx >= 6) {
        res = next = 1;
        b->turn++;
        D_08A28460 = 0;
    }
    for (int i = 0; i < 2; i++) {
        BattleUnit *u = At(b->units, i);
        if (u) {
            func_0886CBCC(u, 0);
            if (next)
                func_08841500(u);
            u->f124C = 0;
            u->f1250 = 0;
            u->f1254 = 0;
            b->side[i].fF4 = Chara_GetHp(u->actor);
        } else
            b->side[i].fF4 = 0;
        BattleHud *d = func_0884C694();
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
    if (func_0884F118(b, 0))
        b->fF0 |= 1;
    if (next && b->fBC > 0 && b->turn >= b->fBC) {
        if (func_0884BA5C() && !func_0884BAA8())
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
        func_0883B434(b);
    } else if (!next && func_0884DFA4(b, b->actionIdx)) {
        b->f32C |= 0x100;
        func_08838DA4(b);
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
