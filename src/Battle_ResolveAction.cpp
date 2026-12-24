#define BATTLE_UNIT_ARRAY
#include "game/battle.h"
#include "game/battle_hud.h"

struct Turns { HudTurn v[2]; int At(int i) const { if (i < 0 || (unsigned int)i >= 2) return 0; return v[i].id; } };
struct BattleHudView : BattleHud { const HudSlot &Ge(int i) const { return f898[i]; } int Gv(int i) const { if (i < 0 || (unsigned int)i >= 2) return 0; const HudTurn &p = f8F0[i]; return p.id; } int Gw(int i) const { return ((const Turns *)f8F0)->At(i); } int Gx(int i) const { return i < 0 || (unsigned int)i >= 2 ? 0 : f8F0[i].id; } void St(int i, int s) { f8F0[i].id = s; f8F0[i].state = 0; f8F0[i].time = 0; } void Hit(int i) { f898[i].b = -1; f898[i].c = 0; f898[i].d = 2; } void One(int a, int b, int c) { f88C = a; f890 = b; f894 = c; } };

inline bool Bt(unsigned int v, unsigned int b) { return (v & b) != 0; }
extern "C" int rand(void);
struct Rn { unsigned int s; Rn() : s(rand()) {} unsigned short Next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
extern "C" { extern void *g_Camera; extern void *g_Sound; int Sound_PlaySeIndex(void *, int, bool, int, int, int);
void GameCamera_SetMode(void *, int, int); void GameCamera_StartKeyShot(void *, int); int Battle_GetActionTime(int, int); void Battle_SelectUnitAction(Battle *, int, int, int); void Battle_SetChain(Battle *, int); void BattleUnit_StartAction(BattleUnit *, int); int Battle_IsUnitUp(Battle *, int, int); int BattleAction_IsBreak(int); int BattleAction_IsGuard(int); int Battle_GetChain(Battle *); void BattleHud_ShowEven(void *); int BattleAction_IsSkill(int); void BattleUnit_ClearHits(BattleUnit *); int BattleCmd_IsAttack(void *); int BattleCmd_IsBreak(void *); int BattleCmd_IsGuard(void *); int BattleCmd_IsSkill(void *); int Battle_JudgeSkills(Battle *, void **, int, unsigned char *); int Battle_JudgeCmds(Battle *, void **); int Battle_GetUnitActionForCmd(Battle *, int, void *, int); void BattleUnit_UpdateScript(BattleUnit *); void BattleUnit_Update(BattleUnit *); void Battle_StartActions(Battle *); }
struct Hv { BattleHudView *v[256]; }; struct Hw { BattleHudView *h; };
inline void St(Battle *s, int i, int v) { BattleHudView *h = ((BattleHudView *)s->hud); h->f8F0[i].id = v; h->f8F0[i].state = 0; h->f8F0[i].time = 0; }
inline unsigned char Lk(const BattleSide *q, int i, int t) { return q[i].f3C[t]; }
inline void SetT(Battle *s, int i, int a, int b, int c) { s->f3E4[i].f0 = a; s->f3E4[i].f4 = b; s->f3E4[i].f8 = c; }
inline void Se2(int n, bool c) { Sound_PlaySeIndex(g_Sound, n, c, 0, 0x7F, 0x40); }
inline void Se(int n) { Se2(n, 1); }
inline void Draw(Battle *s) { for (int j = 0; j < 2; j++) { s->f338[j] = 0xF; s->f330[j] |= 0x20; s->f330[j] |= 0x100; } GameCamera_SetMode(g_Camera, 0xE, 0); }
inline void Miss(Battle *s) { for (int j = 0; j < 2; j++) { s->f338[j] = 0xF; s->f330[j] |= 0x400; } GameCamera_SetMode(g_Camera, 0xE, 0); }
inline int L39(BattleUnitArray &l, int i) { BattleUnit *u = l.At(i); return u->f1138; }
inline int PI(Battle *s, BattleUnitArray &l, int i) { return Battle_GetActionTime(s->side[i].fBC, L39(l, i)); }
inline void Dn(Battle *s, bool *done, int i, int v) { done[i] = 1; { BattleHudView *h = ((Hv *)s)->v[0xF8]; h->f8F0[i].id = v; h->f8F0[i].state = 0; h->f8F0[i].time = 0; } Se(0x72); }
inline BattleUnit *Gr(BattleUnit **u, int i) { return u[i]; } inline BattleUnit *Gv(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; } inline BattleUnit *Gw(BattleUnitArray &l, int i) { return l.u[i]; } inline BattleUnit *Gx(BattleUnitArray *l, int i) { return l->At(i); }
extern "C" void Battle_ResolveAction(Battle *s)
{
    bool b4 = (s->f348 & 4) != 0, b8 = (s->f348 & 8) != 0, b10 = (s->f348 & 0x10) != 0, b20 = (s->f348 & 0x20) != 0;
    s->f348 = 0;
    if (b8) s->f348 |= 8;
    if (b10) s->f348 |= 0x10;
    if (b20) s->f348 |= 0x20;
    s->f378 = -1; int best = -1;
    if (s->actionIdx == 0 && Gr(s->units.u, 0)) GameCamera_StartKeyShot(g_Camera, Gr(s->units.u, 0)->kind);
    if (!b4) { if (s->actionIdx == 0) ((BattleHudView *)s->hud)->One(1, 0, 0); else ((BattleHudView *)s->hud)->One(s->actionIdx + 1, 0, 0); }
    for (int i = 0; i < 2; i++) {
        BattleUnit *u = s->units.At(i);
        if (u) { BattleUnit_ClearHits(u); u->f113C = 0; u->f1140 = 0; }
        s->side[i].fC0 = 0; s->f330[i] = 0; s->f338[i] = 0;
    }
    bool done[2]; unsigned char any = 0;
    for (int i = 0; i < 2; i++) {
        done[i] = 0;
        BattleUnit *u = s->units.At(i);
        if (!u) continue;
        void *c = (void *)s->side[i].cmd[s->actionIdx];
        if (u->f17C > 0) Dn(s, done, i, 2);
        else if (Bt(u->statusMask, 2) && BattleCmd_IsAttack(c)) Dn(s, done, i, 3);
        else if ((u->statusMask & 1) && BattleCmd_IsBreak(c)) Dn(s, done, i, 3);
        else if (Bt(u->statusMask, 4) && BattleCmd_IsGuard(c)) Dn(s, done, i, 3);
        else if (Bt(u->statusMask, 8) && BattleCmd_IsSkill(c)) Dn(s, done, i, 3);
        else if (Bt(u->f140, 8) && Lk(s->side, i, s->actionIdx)) Dn(s, done, i, 4);
        if (done[i]) {
            any = 1;
            BattleUnit_StartAction(u, 0);
            if (i == 0 && (s->f384 & 1)) { Battle_SetChain(s, 0); s->f384 &= ~1; }
            else if (i == 1 && (s->f384 & 2)) { Battle_SetChain(s, 0); s->f384 &= ~2; }
            if (((BattleHudView *)s->hud)->Ge(i).d != -1 && ((BattleHudView *)s->hud)->Ge(i).a != -1) ((BattleHudView *)s->hud)->Hit(i);
        }
    }
    if (any) {
        if (done[0] && done[1]) { best = 2; s->f330[0] |= 2; s->f330[1] |= 2; }
        else for (int i = 0; i < 2; i++) {
            int o = i == 0; if (!done[i]) { int id;
            if (i == 0 && (s->f384 & 1)) { Battle_SelectUnitAction(s, 0, 0, 0); best = 0; id = s->side[i].fBC; }
            else if (i == 1 && (s->f384 & 2)) { Battle_SelectUnitAction(s, 1, 0, 0); best = 1; id = s->side[i].fBC; }
            else {
                void *cs[2]; cs[i] = (void *)s->side[i].cmd[s->actionIdx]; cs[o] = 0;
                unsigned char t = 0; int r = Battle_JudgeSkills(s, cs, s->actionIdx - 1, &t);
                if (r == -1) r = Battle_JudgeCmds(s, cs);
                if (r != -1) { Battle_SelectUnitAction(s, i, 0, 1); best = r; id = s->side[i].fBC; }
                else { best = -1; Miss(s); id = s->side[i].fBC; }
            }
            if (id == 8) { s->f330[o] |= 0x400; Draw(s); } }
        }
    } else if ((s->f384 & 1) || (s->f384 & 2)) {
        int w = 1; if (s->f384 & 1) w = 0;
        { int z = 0; Battle_SelectUnitAction(s, w, z, 0); } best = w != 0;
    } else {
        unsigned char q = 0;
        if ((s->f384 & 4) || (s->f384 & 8)) q = 1; else Battle_SetChain(s, 0);
        int ids[2]; ids[1] = ids[0] = -1; unsigned char ok = 1;
        for (int i = 0; i < 2; i++) {
            int r = Battle_GetChain(s);
            BattleUnit *u = s->units.At(i);
            if (q) { s->fEC = 0; r = s->fEC; int x = -1; if (u) x = u->state; if (x != 4 && x != 0xC && x != 0xD) r = 1; }
            ids[i] = s->side[i].fBC = Battle_GetUnitActionForCmd(s, i, (void *)s->side[i].cmd[s->actionIdx], r);
            if (!Battle_IsUnitUp(s, i, s->actionIdx)) { s->f330[i] |= 2; if (ok) ok = 0; }
        }
        int r = s->f380;
        if (ok) {
            if (r == -1) {
                void *cs[2]; cs[0] = (void *)s->side[0].cmd[s->actionIdx]; cs[1] = (void *)s->side[1].cmd[s->actionIdx];
                unsigned char t = 0; r = Battle_JudgeSkills(s, cs, s->actionIdx - 1, &t);
                if (r == -1) r = Battle_JudgeCmds(s, cs);
            }
        } else r = (s->f330[0] & 2) != 0;
        int same = 0; best = r;
        if (r == -1) Miss(s);
        else if (r == 2) {
            if (ids[0] == 8 && ids[1] == 8) {
                for (int j = 0; j < 2; j++) { s->f338[j] = 0xF; s->f330[j] |= 0x20; }
                GameCamera_SetMode(g_Camera, 0xE, 0); BattleHud_ShowEven(((BattleHudView *)s->hud));
            }
            if (ids[0] == 8 || ids[1] == 8) { for (int j = 0; j < 2; j++) s->f330[j] |= 8; }
            else {
                Rn g; int p = g.Next() % 100 + 1; int th = 0x32;
                if (BattleAction_IsBreak(ids[0]) && BattleAction_IsBreak(ids[1])) th = 0x14;
                else if (BattleAction_IsGuard(ids[0]) && BattleAction_IsGuard(ids[1])) th = 0x21;
                if (th >= p) same = 1;
                for (int i = 0; i < 2; i++) {
                    int o = i == 0;
                    int a = PI(s, s->units, i), b = PI(s, s->units, o);
                    if (b < a) s->f338[o] = a - b;
                    if (same) s->f330[i] |= 8;
                    else { { BattleUnit *u = s->units.At(i); u->f1140 |= 0x10; } s->f330[i] |= 0x10; }
                }
            }
        }
        else if (r == 3) { { BattleUnitArray &l = s->units; l.u[0]->f1140 |= 0x10; } BattleUnit_StartAction(Gr(s->units.u, 0), 0); BattleUnit_UpdateScript(Gr(s->units.u, 0)); BattleUnit_Update(Gr(s->units.u, 0)); if (ids[1] == 8) BattleUnit_StartAction(Gr(s->units.u, 1), 8); else { BattleUnit_StartAction(Gr(s->units.u, 1), 0); s->f330[1] |= 0x80; } }
        else if (r == 5) { { BattleUnitArray &l = s->units; l.u[0]->f1140 |= 0x10; } BattleUnit_StartAction(Gr(s->units.u, 0), 0); BattleUnit_UpdateScript(Gr(s->units.u, 0)); BattleUnit_Update(Gr(s->units.u, 0)); if (ids[1] != 8) { BattleUnit_StartAction(Gr(s->units.u, 1), 0); s->f330[1] |= 2; s->f330[1] |= 4; } }
        else if (r == 4) { { BattleUnitArray &l = s->units; l.u[1]->f1140 |= 0x10; } BattleUnit_StartAction(Gr(s->units.u, 1), 0); BattleUnit_UpdateScript(Gr(s->units.u, 1)); BattleUnit_Update(Gr(s->units.u, 1)); if (ids[0] == 8) BattleUnit_StartAction(Gr(s->units.u, 0), 8); else { BattleUnit_StartAction(Gr(s->units.u, 0), 0); s->f330[0] |= 0x80; } }
        else if (r == 6) { { BattleUnitArray &l = s->units; l.u[1]->f1140 |= 0x10; } BattleUnit_StartAction(Gr(s->units.u, 1), 0); BattleUnit_UpdateScript(Gr(s->units.u, 1)); BattleUnit_Update(Gr(s->units.u, 1)); if (ids[0] != 8) { BattleUnit_StartAction(Gr(s->units.u, 0), 0); s->f330[0] |= 2; s->f330[0] |= 4; } }
        else if (r == 7) { s->f330[0] |= 0x200; { BattleUnitArray &l = s->units; l.u[1]->f1140 |= 0x10; } s->f338[0] = Battle_GetActionTime(s->side[1].fBC, Gr(s->units.u, 1)->f1138); }
        else if (r == 8) { s->f330[1] |= 0x200; { BattleUnitArray &l = s->units; l.u[0]->f1140 |= 0x10; } s->f338[1] = Battle_GetActionTime(s->side[0].fBC, Gr(s->units.u, 0)->f1138); }
        else if (r == 9) { s->f330[0] |= 0x200; { BattleUnitArray &l = s->units; l.u[1]->f1140 |= 0x10; } s->f338[0] = 0x270F; }
        else if (r == 10) { s->f330[1] |= 0x200; { BattleUnitArray &l = s->units; l.u[0]->f1140 |= 0x10; } s->f338[1] = 0x270F; }
        else if (r == 11) { s->f330[0] |= 0x200; { BattleUnitArray &l = s->units; l.u[1]->f1140 |= 0x10; } s->f338[0] = 0x270F; }
        else if (r == 12) { s->f330[1] |= 0x200; { BattleUnitArray &l = s->units; l.u[0]->f1140 |= 0x10; } s->f338[1] = 0x270F; }
        else for (int i = 0; i < 2; i++) {
            if (s->f330[i] & 2) continue;
            if (BattleAction_IsSkill(ids[i])) { s->f330[i] |= 2; continue; }
            if (ids[i] == 0x1F || ids[i] == 0x20) { s->f330[i] |= 2; continue; }
            int o = i == 0;
            if (ok) {
                if (ids[i] == 8 || ids[o] == 8) {
                    if (ids[i] == 8 && i == r) {
                        if ((s->f330[o] & 2) || ids[o] == -1 || BattleAction_IsSkill(ids[o]) || ids[o] == 0x1F || ids[o] == 0x20) Draw(s);
                        else { s->f330[i] |= 0x20; s->f338[i] = PI(s, s->units, o) + 9; }
                    } else if (ids[o] == 8 && i != r) { { BattleUnit *u = s->units.At(i); u->f1140 |= 0x10; } { BattleUnit *u = s->units.At(i); u->f1140 |= 0x80; } }
                } else if (r == 0 || r == 1) {
                    if (i != r) { int a = PI(s, s->units, i), b = PI(s, s->units, o); int x = 0; if (b >= a) x = (int)((b + b - a) * 0.5f); s->f338[i] = x; }
                }
            } else if (ids[i] == -1 || ids[o] == -1) {
                if (ids[i] == 8 && ids[o] == -1) Draw(s);
                else if (ids[i] == -1) { s->f330[i] |= 2; s->f330[i] |= 4; }
            }
            int w = 0; if (i == r) w = 1;
            if (w) { BattleUnit *u = s->units.At(i); u->f1140 |= 0x10; }
        }
        if (q) Battle_SetChain(s, 0);
    }
    s->f32C &= ~1;
    int hit = 0;
    for (int i = 0; i < 2; i++) {
        int o = i == 0;
        if (best == i && !(s->f330[i] & 0x100)) {
            int n = s->side[i].fD0 % 6 + 1; s->side[i].fD4 = n; int k = n - 1;
            if (n == 1) { SetT(s, i, 1, n, -1); hit = 1; if (((BattleHudView *)s->hud)->Ge(o).d != -1 && ((BattleHudView *)s->hud)->Ge(o).a != -1) SetT(s, o, 3, -1, -1); }
            else if (n >= 2) { s->f3E4[i].f0 = 2; s->f3E4[i].f4 = n; hit = 1; s->f3E4[i].f8 = k; }
            s->side[i].fC1[s->actionIdx] = 1; s->side[i].fD0++;
        } else {bool w = 0; if (best == i) if (s->f330[i] & 0x100) w = 1; s->side[i].fC1[s->actionIdx] = w; s->side[i].fD4 = 0; s->side[i].fD0 = 0;
        }
        if (((Hv *)s)->v[0xF8]->Gw(i) == -1) {
            if ((s->f330[i] & 2) && BattleCmd_IsSkill((void *)s->side[i].cmd[s->actionIdx])) { St(s, i, 0); Se(0x72); }
            if (!s->side[i].cmd[s->actionIdx]) St(s, i, 1);
        }
    }
    if (!hit) for (int i = 0; i < 2; i++) {
        if (((BattleHudView *)s->hud)->Ge(i).d != -1 && ((BattleHudView *)s->hud)->Ge(i).a != -1) {
            if ((s->side[0].fBC == 8 && s->side[1].fBC != 0) || (best >= 3 && best < 7)) ((BattleHudView *)s->hud)->Hit(i);
            else SetT(s, i, 3, -1, -1);
        }
    }
    if (best == 0) { s->side[0].fDC[s->actionIdx] = 2; s->side[1].fDC[s->actionIdx] = 1; }
    else if (best == 1) { s->side[0].fDC[s->actionIdx] = 1; s->side[1].fDC[s->actionIdx] = 2; s->fC8 &= ~1; }
    else if (best == 2) { s->side[0].fDC[s->actionIdx] = 0; s->side[1].fDC[s->actionIdx] = 0; s->fC8 &= ~1; }
    else if (best == 3) { s->side[0].fDC[s->actionIdx] = 2; s->side[1].fDC[s->actionIdx] = 2; }
    else if (best == 4) { s->side[0].fDC[s->actionIdx] = 2; s->side[1].fDC[s->actionIdx] = 2; }
    else if (best == 5) { s->side[0].fDC[s->actionIdx] = 2; s->side[1].fDC[s->actionIdx] = 1; }
    else if (best == 6) { s->side[0].fDC[s->actionIdx] = 1; s->side[1].fDC[s->actionIdx] = 2; s->fC8 &= ~1; }
    else { s->side[0].fDC[s->actionIdx] = 0; s->side[1].fDC[s->actionIdx] = 0; }
    s->actions[s->actionIdx] = best; s->f32C |= 2;
    Battle_StartActions(s);
    s->f380 = -1;
}
