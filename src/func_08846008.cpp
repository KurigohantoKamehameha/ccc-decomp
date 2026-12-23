#include "game/actor.h"
#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/layout.h"
struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *); void Vfpu_Vec3Add(V *, const V *, const V *); void Vfpu_Vec3Scale(V *, const V *, float); void Vfpu_Vec3Normalize(V *, const V *);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Add(V &o, const V &a, const V &b) { const V *q = &b; V r; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline void Mul(V &o, const V &a, float k) { const V *q = &a; V r; Vfpu_Vec3Scale(&r, q, k); Copy(o, r); }
inline void Nrm(V &o, const V &a) { V r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
struct Fl { int w[3]; };

struct BattleUnitView : BattleUnit {
    void Up() { int *p = &f12A0; *p = *p + 1; }
    void PutPos(V *r) const { r->x = position.x; r->y = position.y; r->z = position.z; }
};

extern "C" {
void func_088673F8(BattleUnitView *, int, int, int); void func_088438D4(void *, int); void func_08841F10(BattleUnitView *, int, int);
void Layout_PlayMotion(void *, int, int, int); void Actor_SetRotationVec(Actor *, V *); void func_08845964(BattleUnitView *); void Actor_SetSpeed(Actor *, float);
int func_0883FE08(int); int func_0883FE44(int); void func_0884106C(BattleUnitView *, V *); void func_08841E04(BattleUnitView *, int); void func_08843434(BattleUnitView *, int);
void func_08842C6C(BattleUnitView *, int, int, int, int, int); int func_088445A4(BattleUnitView *, int); void func_0884151C(BattleUnitView *, int, int); int func_0884BDEC(BattleUnitView *);
int func_08849080(BattleUnitView *, int); void func_08849554(BattleUnitView *, int, int); void Actor_SetBlinkMode(Actor *, int); void Flag_Split(int, int *, int *);
void List_ClearNoFail_0899EFF8(int *); void List_ClearNoFail_0899FA78(int *); void List_ClearNoFail_0899F058(int *); void List_ClearNoFail_0899F0B8(int *); void List_ClearNoFail_0899F118(int *); void List_ClearNoFail_0899F178(int *); void List_ClearNoFail_0899F1D8(int *); void List_ClearNoFail_0899F238(int *); void List_ClearNoFail_0899F298(int *); void List_ClearNoFail_0899F2F8(int *); void List_ClearNoFail_0899F358(int *); void List_ClearNoFail_0899F3B8(int *); void List_ClearNoFail_0899F418(int *); void List_ClearNoFail_0899F478(int *); void List_ClearNoFail_0899F4D8(int *); void List_ClearNoFail_0899F538(int *); void List_ClearNoFail_0899F598(int *); void List_ClearNoFail_0899F5F8(int *); void List_ClearNoFail_0899F658(int *); void List_ClearNoFail_0899F6B8(int *); void List_ClearNoFail_0899F718(int *); void List_ClearNoFail_0899F778(int *); void List_ClearNoFail_0899F7D8(int *); void List_ClearNoFail_0899F838(int *); void List_ClearNoFail_0899F898(int *); void List_ClearNoFail_0899F8F8(int *); void List_ClearNoFail_0899F958(int *); void List_ClearNoFail_0899F9B8(int *); void List_ClearNoFail_0899FA18(int *);
}

inline bool Bt(const int (*f)[3], int i, int n) { int w, k; Flag_Split(n, &w, &k); return (f[i][w] & (1 << k)) != 0; }
inline bool Any(BattleUnit *u) { int n = 0; for (int i = 0; i < 7; i++) if (Bt((const int (*)[3])((Fl *)u->effects), i, 0x18)) n++; return n > 0; }
inline int Cmd(Battle *b, int i) { int *p = b->actions; p += i; return *p; }
inline void Vis(Actor *a, unsigned char v) { a->resource.f1C0 = v; }
extern "C" void func_08846008(BattleUnitView *s, int st, int arg)
{
    if (st < 0 || st >= 0x29) return;
    if ((st == 1 || st == 2) && (s->kind == 0x28 || s->kind == 0x27)) return;

    if (s->kind == 0x19 && s->f8 && s->f8->kind == 6 && s->state == 0x1F) func_088673F8((BattleUnitView *)s->f8, 0, 0, 0);
    if (s->kind == 0x15 && s->state == 0x1F && s->f4) func_088438D4(s->f4, 0);
    if (s->positionSaved && s->state != st && Battle_Get()) { (*(V *)&s->position) = (*(V *)&s->savedPosition); func_08841F10(s, 1, 1); s->positionSaved = 0; }

    int hit = 0;
    if (st == 0x1F) {
        int k = s->kind, cur = s->state;
        if (k == 0x11 || k == 0x13 || k == 0x15 || k == 0x16 || k == 0x23 || k == 0x27 || k == 0x20 || k == 0x22 || k == 0x28 || k == 0x29 || k == 0x24 || k == 0x25 || k == 0x14 || k == 0x26 || k == 0x12 || k == 0x21 || k == 0x2D) hit = 1;
        if (cur != st) (*(int *)((char *)s + 0x12A0))++;
    }
    if ((s->kind == 0x12 || s->kind == 0x21) && st == 0x1F && s->state != st) Layout_PlayMotion((int *)s->layout, 0, 1, 0);
    if ((s->kind == 0x12 || s->kind == 0x21) && (st == 0x1D)) hit = 1;
    if ((s->kind == 0x24) && (st == 0x18 || st == 0x1A)) hit = 1;
    if ((s->kind == 0x25) && (st == 0x18 || st == 0x1A)) hit = 1;
    if ((s->kind == 0x26) && (st == 0x18 || st == 0x1A)) hit = 1;
    if ((s->kind == 0x13) && (st == 0x1C)) hit = 1;
    if ((s->kind == 0x14) && (st == 0x18)) hit = 1;
    if ((s->kind == 0x22) && (st == 0x18 || st == 0x19)) hit = 1;
    if ((s->kind == 0x23) && (st == 0x14 || st == 0x15 || st == 0x18 || st == 0x19 || st == 0x1A)) hit = 1;
    if ((s->kind == 0x27 || s->kind == 0x20) && (st == 0x18 || st == 0x1A)) hit = 1;
    if ((s->kind == 0x29) && (st == 0x19)) hit = 1;
    if ((s->kind == 0x28) && (st == 0x18 || st == 0x19 || st == 0x1A)) hit = 1;
    if ((s->kind == 0x10) && (st == 0x19)) hit = 1;
    if ((s->kind == 0x61 || s->kind == 0x62 || s->kind == 0x63 || s->kind == 0x64 || s->kind == 0x65) && (st == 0x18)) hit = 1;
    if ((s->kind == 0x11) && (st == 0x1A || st == 0x1B)) hit = 1;
    if (hit && !s->positionSaved) {
        V t, z; V *pt = &t, *pz = &z;
        s->positionSaved = 1; s->PutPos(&t);
        (*(V *)&s->savedPosition) = t;
        z.x = 0.0f; z.y = 0.0f; z.z = 0.0f;
        (*(V *)&s->position) = z;
        t.x = 0.0f; t.y = 0.0f; t.z = 0.0f;
        (*(V *)(V *)&s->rotation) = t;
        Actor_SetRotationVec(s->actor, (V *)&s->rotation);
        func_08841F10(s, 0, 0);
        func_08845964(s);
    }
    if (s->kind == 0x12 && st == 0x1C) {
        Battle *b = Battle_Get();
        if (b) { int c = Cmd(b, b->actionIdx); if (c != 11 && c != 12) func_088673F8(s, 0, 1, 0); }
    }
    if (!(s->state >= 0x24 && s->state < 0x29)) s->lastState = s->state;
    s->state = st;
    s->frame = 0;
    List_ClearNoFail_0899EFF8(&s->pendingEntries);
    List_ClearNoFail_0899FA78(&s->messages);
    List_ClearNoFail_0899F058(&s->cameraEvents);
    List_ClearNoFail_0899F0B8(&s->events11DC);
    List_ClearNoFail_0899F118(&s->events11E0);
    List_ClearNoFail_0899F178(&s->events11E8);
    List_ClearNoFail_0899F1D8(&s->events11EC);
    List_ClearNoFail_0899F238(&s->effectEvents);
    List_ClearNoFail_0899F298(&s->events11F4);
    List_ClearNoFail_0899F2F8(&s->events11F8);
    List_ClearNoFail_0899F358(&s->events11FC);
    List_ClearNoFail_0899F3B8(&s->events1200);
    List_ClearNoFail_0899F418(&s->handEvents);
    List_ClearNoFail_0899F478(&s->weaponEvents);
    List_ClearNoFail_0899F4D8(&s->events120C);
    List_ClearNoFail_0899F538(&s->events1210);
    List_ClearNoFail_0899F598(&s->events1214);
    List_ClearNoFail_0899F5F8(&s->events1218);
    List_ClearNoFail_0899F658(&s->events121C);
    List_ClearNoFail_0899F6B8(&s->events1220);
    List_ClearNoFail_0899F718(&s->events1224);
    List_ClearNoFail_0899F778(&s->events1228);
    List_ClearNoFail_0899F7D8(&s->events122C);
    List_ClearNoFail_0899F838(&s->moveEvents);
    List_ClearNoFail_0899F898(&s->events1234);
    List_ClearNoFail_0899F8F8(&s->events1238);
    List_ClearNoFail_0899F958(&s->events123C);
    List_ClearNoFail_0899F9B8(&s->textEvents);
    List_ClearNoFail_0899FA18(&s->events1244);
    s->f138 = 0;
    Actor_SetSpeed(s->actor, 1.0f);
    switch (st) {
    case 1: case 2:
        s->moveTime = 0; s->moveLength = s->frames; (*(V *)&s->moveStart) = (*(V *)&s->position);
        if (s->state == 1) {
            if (!func_0883FE08(s->kind)) { V p, h, n, d; V *w = &d, *pp = &p; func_0884106C(s, w); Nrm(n, d); Mul(h, n, s->speed); Add(p, (*(V *)&s->position), h); (*(V *)&s->moveTarget) = p; }
            else func_08841E04(s, 0x3EB);
        } else if (!func_0883FE44(s->kind)) { V p, h, m, n, d; V *w = &d, *pp = &p; func_0884106C(s, w); Nrm(n, d); m.x = -n.x; m.y = -n.y; m.z = -n.z; Mul(h, m, s->speed); Add(p, (*(V *)&s->position), h); (*(V *)&s->moveTarget) = p; }
    case 3: break;
    case 6: func_08843434(s, 4); break;
    case 8: if (s->kind == 0x29) func_08842C6C(s, 0x336601E, 0, -1, 1, 4); break;
    }
    int ac = arg; if (ac == 0) ac = func_088445A4(s, s->state);
    if (ac != 0x3E8) func_0884151C(s, ac, 0);
    Vis(s->actor, 0);
    if (s->state >= 0x24 && s->state < 0x29) func_08845964(s);
    if (s->state == 4 && func_0884BDEC(s) && !Any((BattleUnit *)s)) func_08849080(s, 7);
    else if (s->state == 7 && func_0884BDEC(s)) func_08849554(s, 0x15, 0);
    else if (s->state == 6) func_08849554(s, 9, 0);
    if (s->state == 4 || s->state == 5) Actor_SetBlinkMode(s->actor, 1);
    else if (s->lastState == 4 || s->state == 5) { if (Battle_Get()) Actor_SetBlinkMode(s->actor, 2); else Actor_SetBlinkMode(s->actor, 0); }
}
