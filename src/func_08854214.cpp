#include "game/script.h"

extern "C" { void List_ClearNoFail_0899F058(int *); void List_ClearNoFail_0899F0B8(int *); void List_ClearNoFail_0899F178(int *); void List_ClearNoFail_0899F238(int *); void List_ClearNoFail_0899F298(int *); void List_ClearNoFail_0899F2F8(int *); void List_ClearNoFail_0899F358(int *); void List_ClearNoFail_0899F3B8(int *); void List_ClearNoFail_0899F598(int *); void List_ClearNoFail_0899F5F8(int *); void List_ClearNoFail_0899F658(int *); void List_ClearNoFail_0899F6B8(int *); void List_ClearNoFail_0899F7D8(int *); void List_ClearNoFail_0899F898(int *); void List_ClearNoFail_0899F8F8(int *); void List_ClearNoFail_0899F958(int *); void List_ClearNoFail_0899F9B8(int *); void List_ClearNoFail_0899FA18(int *); }
struct Unit { char _0[0x11D8]; int e[28]; };
inline void Kill(Unit *u) { List_ClearNoFail_0899F058(&u->e[0]); List_ClearNoFail_0899F0B8(&u->e[1]); List_ClearNoFail_0899F178(&u->e[4]); List_ClearNoFail_0899F298(&u->e[7]); List_ClearNoFail_0899F2F8(&u->e[8]); List_ClearNoFail_0899F358(&u->e[9]); List_ClearNoFail_0899F3B8(&u->e[10]); List_ClearNoFail_0899F5F8(&u->e[16]); List_ClearNoFail_0899F658(&u->e[17]); List_ClearNoFail_0899F6B8(&u->e[18]); List_ClearNoFail_0899F7D8(&u->e[21]); List_ClearNoFail_0899F598(&u->e[15]); List_ClearNoFail_0899F238(&u->e[6]); List_ClearNoFail_0899F898(&u->e[23]); List_ClearNoFail_0899F8F8(&u->e[24]); List_ClearNoFail_0899F958(&u->e[25]); List_ClearNoFail_0899F9B8(&u->e[26]); List_ClearNoFail_0899FA18(&u->e[27]); }
struct Ls { Unit *u[4]; Unit *At(int i) const { if (i < 0 || i >= 4) return 0; return u[i]; } int Has(int i) const { int r = At(i) != 0; return r; } };
struct Ev { int a, b; };
struct Evs { Ev e[10]; };
struct Bi { char pad0[0x6E4]; Evs f6E4; Evs f734; };
struct Bt { char pad0[0x360]; Bi* f360; };
struct Snd; struct Mg; struct Eff;
struct S { char pad0[0x34]; unsigned char f34; char pad35[0x1B]; int f50; char pad54[0x88]; int fDC; int* fE0; int fE4; char padE8[0xC]; Ls fF4; char pad104[0x21C]; int f320; char pad324[0x8]; int f32C; char pad330[0x18]; int f348; int f34C; int f350; int f354; unsigned char f358; char pad359[0xB]; int f364; int f368; int f36C; Unit* f370; char pad374[0x58]; int f3CC; int f3D0; char pad3D4[0xC]; int* f3E0; char pad3E4[0x3C]; unsigned char f420; char pad421[0x3]; };
extern "C" { extern Bt *g_Battle; extern Snd *g_Sound; extern Mg *D_08A27468; extern Eff *D_08A286B8;
void func_0883FAFC(void); void BattleEffect_Open(int *); void func_0883C950(void); void func_0883C97C(void); int func_0883C9A8(void); void func_0883C9E4(void); void Battle_Enter(S *); int func_0883CA3C(void); void BattleEffect_UpdateCurrentLoad(void);
int Sound_IsStreamPlaying(Snd *, int); void Sound_PlayVoice(Snd *, int, int, int, int, int); void func_0885A218(int *); void func_0882FBE0(Mg *, int, int); void func_0882D470(Mg *, int); void func_08838408(S *); void func_08858F8C(Eff *); int func_0883CD00(void);
int Game_IsCatchUpStep(void); int func_0883CC1C(int); void func_0884AC7C(int); void func_0884B664(int); void func_08840E80(Unit *); void func_0885368C(S *); void func_0883E3B0(S *); void func_08853C54(S *); void func_0884F8E4(S *); void func_088575F0(int *);
void func_0882D884(Mg *, int); void func_0882D8A0(Mg *, int); void func_0882E180(Mg *); void func_08869624(Unit *, int, int, int, int); void func_08845964(Unit *); }
struct Step { Unit *const *p; int i; Step(Unit *const *a, int b) : i(b) { p = a; } };
inline void KillAll(S *s)
{
    int i;
    Unit *w;
    unsigned h;
    int in;
    Unit *const *p;
    i = 0;
    in = 1;
    w = s->fF4.u[0];
    h = w != 0;
    p = s->fF4.u;
    do {
        if (i < 0 || !in) w = 0; else w = *p;
        h = w != 0;
        if (h) {
            Unit *cur = ((i < 0 || !in) ? 0 : *p);
            Step st(p, i);
            Unit *u = cur;
            Kill(u);
            p = st.p;
            i = st.i;
        }
        i++;
        in = i < 4;
        p++;
    } while (in);
}
extern "C" void func_08854214(S *s)
{
    switch (s->fE4) {
    case 0: break;
    case 1: func_0883FAFC(); BattleEffect_Open(&s->f50); s->fE4 = 2; break;
    case 2: func_0883C950(); s->fE4 = 3; break;
    case 3: func_0883C97C(); if (func_0883C9A8()) { s->fE4 = 4; func_0883C9E4(); } break;
    case 4: Battle_Enter(s); s->fE4 = 5; break;
    case 5: {
        if (!func_0883CA3C()) BattleEffect_UpdateCurrentLoad();
        if (s->f420 && !Sound_IsStreamPlaying(g_Sound, 0)) { int id = s->f320; unsigned char play = 1; Sound_PlayVoice(g_Sound, id, 0, play, 0xF, 0x7F); s->f420 = 0; }
        func_0885A218(s->f3E0);
        if (s->f368 != -1) {
            if (--s->f364 < 0) { func_0882FBE0(D_08A27468, 7, 0); s->f370 = s->fF4.At(s->f36C); func_0882D470(D_08A27468, s->f368); s->f368 = -1; s->f36C = 0; }
        }
        bool stop = false;
        if (s->f348 & 1) { if (--s->f34C < 0) { s->f348 &= ~1; s->f358 = 0; } stop = 1; }
        else if (s->f348 & 2) { int n = --s->f350; if (n < 0) s->f348 &= ~2; else if (n % s->f354) stop = 1; }
        if (s->f32C & 0x10) func_08838408(s);
        func_08858F8C(D_08A286B8);
        int v = func_0883CD00();
        if (stop) {
            if (!s->f34 && v != 3 && !Game_IsCatchUpStep()) { v = func_0883CC1C(v); if (v) func_0884AC7C(v); }
            return;
        }
        Script_Update((Script *)s->fE0, 1);
        if (v != 3) { int t = func_0883CC1C(v); if (t) func_0884B664(t); }
        for (int i = 0; i < 4; i++) if (s->fF4.Has(i)) func_08840E80(s->fF4.At(i));
        if (s->fDC == 5) func_0885368C(s);
        func_0883E3B0(s);
        if (s->fDC == 5) func_08853C54(s);
        func_0884F8E4(s);
        bool two = false;
        if (s->f3CC & 1) {
            if (s->f3D0 <= 0) {
                func_088575F0(s->f3E0); s->f3CC = 0;
                Evs b = g_Battle->f360->f6E4; func_0882D884(D_08A27468, 0);
                if (b.e[8].a > 0) { s->f34C = b.e[8].a; s->f348 |= 1; }
                KillAll(s);
            } else s->f3D0--;
        } else if (s->f3CC & 2) {
            if (s->f3D0 <= 0) {
                func_088575F0(s->f3E0); s->f3CC = 0;
                Evs b = g_Battle->f360->f734; func_0882D8A0(D_08A27468, 0);
                if (b.e[8].a > 0) { s->f34C = b.e[8].a; s->f348 |= 1; }
                {
    int i;
    Unit *w;
    unsigned h;
    int in;
    Unit *const *p;
    i = 0;
    in = 1;
    w = s->fF4.u[0];
    h = w != 0;
    p = s->fF4.u;
    do {
        if (i < 0 || !in) w = 0; else w = *p;
        h = w != 0;
        if (h) {
            Unit *cur = ((i < 0 || !in) ? 0 : *p);
            Step st(p, i);
            Unit *u = cur;
            Kill(u);
            p = st.p;
            i = st.i;
        }
        i++;
        in = i < 4;
        p++;
    } while (in);
}
                two = 1;
            } else s->f3D0--;
        }
        func_0882E180(D_08A27468);
        if (two) for (int i = 0; i < 2; i++) func_08869624(s->fF4.At(i), 0xC, 0, 0, 0);
        if (!s->f34 && v != 3 && !Game_IsCatchUpStep()) { v = func_0883CC1C(v); if (v) func_0884AC7C(v); }
        for (int i = 0; i < 4; i++) if (s->fF4.Has(i)) func_08845964(s->fF4.At(i));
        break; }
    }
}
