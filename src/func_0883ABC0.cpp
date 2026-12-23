#include "game/battle.h"
#include "game/battle_unit.h"
struct Ls { BattleUnit *u[4]; BattleUnit *At(int i) const { if (i < 0 || i >= 4) return 0; return u[i]; } };

struct T { int a, b, c; };
struct Ar { int v[11]; int At(int i) const { return v[i]; } };

struct Mg;
extern "C" { extern Mg *g_Camera; void List_ClearNoFail_0899F058(int *); void List_ClearNoFail_0899F0B8(int *); void List_ClearNoFail_0899F178(int *); void List_ClearNoFail_0899F298(int *); void List_ClearNoFail_0899F2F8(int *); void List_ClearNoFail_0899F358(int *); void List_ClearNoFail_0899F3B8(int *); void List_ClearNoFail_0899F5F8(int *); void List_ClearNoFail_0899F658(int *); void List_ClearNoFail_0899F6B8(int *); void List_ClearNoFail_0899F7D8(int *); void List_ClearNoFail_0899F598(int *); void List_ClearNoFail_0899F238(int *); void List_ClearNoFail_0899F898(int *); void List_ClearNoFail_0899F8F8(int *); void List_ClearNoFail_0899F958(int *); void List_ClearNoFail_0899F9B8(int *); void List_ClearNoFail_0899FA18(int *); int func_0883A75C(Battle *, int, int); void func_08840E80(BattleUnit *); void func_088438D4(BattleUnit *, int); int func_088423E0(BattleUnit *); void func_08857ABC(struct BattleHud *, int, int); bool func_0884F118(Battle *, bool); int func_088373B0(int); void func_0884F5B0(Battle *, int, int, int); void func_08869624(BattleUnit *, int, int, int, int);
int func_0884F3B0(Battle *, int, int, bool, bool, bool); void func_08863500(BattleUnit *); int func_088423AC(BattleUnit *); void GameCamera_StartKeyShot(Mg *, int); int func_08837C9C(Battle *, int); int func_0883CD00(void); int Battle_HasRevive(Battle *); void Battle_StartRevive(Battle *); void func_08837CE0(Battle *); int func_08838AF4(Battle *); void func_08838AFC(Battle *); int func_08838304(Battle *); void func_08838358(Battle *); int func_0883B864(Battle *); }
inline void Kill(BattleUnit *u) { List_ClearNoFail_0899F058(&u->cameraEvents); List_ClearNoFail_0899F0B8(&u->events11DC); List_ClearNoFail_0899F178(&u->events11E8); List_ClearNoFail_0899F298(&u->events11F4); List_ClearNoFail_0899F2F8(&u->events11F8); List_ClearNoFail_0899F358(&u->events11FC); List_ClearNoFail_0899F3B8(&u->events1200); List_ClearNoFail_0899F5F8(&u->events1218); List_ClearNoFail_0899F658(&u->events121C); List_ClearNoFail_0899F6B8(&u->events1220); List_ClearNoFail_0899F7D8(&u->events122C); List_ClearNoFail_0899F598(&u->events1214); List_ClearNoFail_0899F238(&u->effectEvents); List_ClearNoFail_0899F898(&u->events1234); List_ClearNoFail_0899F8F8(&u->events1238); List_ClearNoFail_0899F958(&u->events123C); List_ClearNoFail_0899F9B8(&u->textEvents); List_ClearNoFail_0899FA18(&u->events1244); }
inline bool Pos(int v) { return v > 0; }
extern "C" int func_0883ABC0(Battle *s)
{
    int res = 0; bool b5 = 0; bool b4 = 0;
    for (int i = 0; i < 2; i++) {
        int fl = s->f330[i];
        if (fl & 4) continue;
        BattleUnit *u = Battle_UnitAt(s->units, i); BattleUnit *t = u->f4;
        if (u->f17C > 0) { s->f330[i] = fl | 4; continue; }
        if (s->f338[i]) s->f338[i]--;
        if (fl & 0x400) { if (s->f338[i] <= 0) { s->f330[i] = fl & ~0x400; s->f330[i] |= 4; } }
        else if (fl & 0x200) {
            if (s->f338[i] < 2) {
                if (((Ar *)s->actions)->At(s->actionIdx) == 0xB || ((Ar *)s->actions)->At(s->actionIdx) == 0xC) {
                    func_0883A75C(s, i, 0); s->f330[i] &= ~0x200; u->f1140 |= 0x10; func_08840E80(u); s->f330[i] |= 1;
                } else {
                    func_088438D4(t, 0); func_0883A75C(s, i, 0); s->f330[i] &= ~0x200; u->f1140 |= 0x10; func_08840E80(u); s->f330[i] |= 1;
                }
            }
        } else if (fl & 0x40) { if (s->f338[i] <= 0) { s->f330[i] = fl & ~0x40; s->f330[i] |= 4; b5 = 1; } }
        else if (fl & 0x80) {
            if (func_088423E0(t)) {
                func_08857ABC(s->hud, 0, 0);
                if (!func_0884F118(s, 1)) {
                    s->f330[i] &= ~0x80;
                    BattleUnit *a = Battle_UnitAt(s->units, i); a->f1140 |= 0x10;
                    if (func_0883A75C(s, i, 0)) {
                        int v = func_088373B0(s->side[i].cmd[s->actionIdx]);
                        s->side[i].fC1[s->actionIdx] = 1; s->side[i].fD0++; s->side[i].fD4++;
                        func_0884F5B0(s, i, v, s->side[i].fD4);
                        s->f3E4[i].f0 = 1; s->f3E4[i].f4 = 1; s->f3E4[i].f8 = -1;
                    } else s->side[i].fC1[s->actionIdx] = 1;
                } else b4 = true;
            }
        } else if (u->f113C & 1) s->f330[i] = fl | 4;
        else if (fl & 0x20) {
            bool k = 0;
            if (!(fl & 8)) if (!(fl & 0x100)) if (s->f338[i] == 8) { k = 1; func_08869624(t, 0xC, 0, 0, 0); Kill(t); t->f1140 &= ~0x10; }
            if (s->f338[i] <= 0) {
                if (!(s->f330[i] & 8)) {
                    if (s->f330[i] & 0x100) s->f330[i] |= 1;
                    else if (!func_0884F118(s, 1)) {
                        int a = 9;
                        switch ((s->side[i].fD4 - 1) % 3) { case 0: a = 9; break; case 1: a = 0xA; break; case 2: a = 0xB; break; }
                        func_0884F3B0(s, i, a, 1, 1, 1); func_0884F5B0(s, i, 1, s->side[i].fD4);
                    } else b4 = true;
                }
                s->f330[i] &= ~0x20;
            }
            if (k) func_08863500(u);
        } else { int e2; int e1 = fl & 1; if (!e1 && (e2 = fl & 2, !e2) && s->f338[i] <= 0) {
            if (func_0883A75C(s, i, 0)) { int v = func_088373B0(s->side[i].cmd[s->actionIdx]); func_0884F5B0(s, i, v, s->side[i].fD4); }
        } else if ((fl & 2) || (fl & 1)) { if (func_088423E0(u)) s->f330[i] |= 4; } }
    }
    int n = 0; BattleUnit *a;
    if (!(s->f3CC & 1) && !(s->f3CC & 2)) for (int i = 0; i < 2; i++) if ((s->f330[i] & 4) && !func_088423AC(Battle_UnitAt(s->units, i)) && (a = Battle_UnitAt(s->units, i), !Pos(a->f128))) n++;
    int go = 0; if (n >= 2 || b4 || s->f384) go = 1; if (go) {
        func_08857ABC(s->hud, 0, 0);
        if (b5) GameCamera_StartKeyShot(g_Camera, Battle_UnitAt(s->units, 0)->kind);
        if (!func_0884F118(s, 0)) {
            s->f32C &= ~2; s->f378 = -1;
            for (int j = 0; j < 2; j++) if (func_08837C9C(s, j)) { s->f378 = j; break; }
            int k = func_0883CD00();
            if (s->actionIdx + 1 >= 6 && (k == 1 || k == 2)) s->f4C--;
            if (Battle_HasRevive(s)) { s->f32C |= 0x20; Battle_StartRevive(s); }
            else if (s->f378 != -1) func_08837CE0(s);
            else if (func_08838AF4(s)) { s->f32C |= 0x40; func_08838AFC(s); }
            else if (func_08838304(s)) { s->f32C |= 0x10; func_08838358(s); }
            else res = func_0883B864(s);
        }
    }
    return res;
}
