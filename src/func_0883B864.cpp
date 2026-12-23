#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/layout.h"
extern "C" {

struct Ent { int f0, f4, f8, fC, f10; };
struct Disp { char p0[0x480]; int f480; char p484[0x414]; Ent e[2]; char p8C0[0x40]; Ent *At(int i) { Ent *p = e; p += i; return p; } Ent *At2(int i) { return e + i; } };
inline int Cc(Disp *d, int i) { Ent *p = d->e; return p[i].fC; }
inline int C0(Disp *d, int i) { Ent *p = d->e; return p[i].f0; }

extern unsigned char D_08A28460;
extern int D_08A29338;
extern void *g_Sound;
void func_0886CBCC(BattleUnit *, void *);
void func_08841500(BattleUnit *);
int func_08826B4C(Actor *);
Disp *func_0884C694(void);
void Layout_SetFlags(void *, int);
int func_0884F118(Battle *, void *);
int func_0884BA5C(void);
int func_0884BAA8(void);
void *EffectSystem_Create(int, int);
void Sound_PlaySeIndex(void *, int, bool, void *, int, int);
int func_08838020(Battle *);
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
            b->side[i].fF4 = func_08826B4C(u->actor);
        } else
            b->side[i].fF4 = 0;
        Disp *d = func_0884C694();
        if (d) {
            if (next) {
                d->e[i].f4 = -1;
                d->e[i].f0 = -1;
                d->e[i].f8 = 0;
                d->e[i].fC = -1;
                d->e[i].f10 = 0;
                Layout_SetFlags(&d->f480, D_08A29338);
            } else
                d->e[i].f10 = 0;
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
    if (!next && func_08838020(b)) {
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
            Disp *d = (Disp *)b->hud;
            if (Cc((Disp *)b->hud, i) != -1 && C0((Disp *)b->hud, i) != -1) {
                d->e[i].f4 = -1;
                d->e[i].f8 = 0;
                d->e[i].fC = 2;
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
