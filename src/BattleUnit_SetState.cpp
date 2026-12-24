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
void BattleUnit_Show(BattleUnitView *, int, int, int); void BattleUnit_ClearEvents(void *, int); void BattleUnit_SetTurnTarget(BattleUnitView *, int, int);
void Layout_PlayMotion(void *, int, int, int); void Actor_SetRotationVec(Actor *, V *); void BattleUnit_Update(BattleUnitView *); void Actor_SetSpeed(Actor *, float);
int CharaId_HasAdvanceCam(int); int CharaId_HasReturnCam(int); void BattleUnit_GetForward(BattleUnitView *, V *); void BattleUnit_StartMotionCamera(BattleUnitView *, int); void BattleUnit_DeleteEffects(BattleUnitView *, int);
void BattleUnit_CreateEffect(BattleUnitView *, int, int, int, int, int); int BattleUnit_PlayStateMotion(BattleUnitView *, int); void BattleUnit_PlayMotion(BattleUnitView *, int, int); int BattleUnit_IsServant(BattleUnitView *);
int BattleUnit_PlayActionVoice(BattleUnitView *, int); void BattleUnit_PlayVoice(BattleUnitView *, int, int); void Actor_SetBlinkMode(Actor *, int); void Flag_Split(int, int *, int *);
void List_ClearNoFail_0899EFF8(int *); void List_ClearNoFail_0899FA78(int *); void List_ClearNoFail_0899F058(int *); void List_ClearNoFail_0899F0B8(int *); void List_ClearNoFail_0899F118(int *); void List_ClearNoFail_0899F178(int *); void List_ClearNoFail_0899F1D8(int *); void List_ClearNoFail_0899F238(int *); void List_ClearNoFail_0899F298(int *); void List_ClearNoFail_0899F2F8(int *); void List_ClearNoFail_0899F358(int *); void List_ClearNoFail_0899F3B8(int *); void List_ClearNoFail_0899F418(int *); void List_ClearNoFail_0899F478(int *); void List_ClearNoFail_0899F4D8(int *); void List_ClearNoFail_0899F538(int *); void List_ClearNoFail_0899F598(int *); void List_ClearNoFail_0899F5F8(int *); void List_ClearNoFail_0899F658(int *); void List_ClearNoFail_0899F6B8(int *); void List_ClearNoFail_0899F718(int *); void List_ClearNoFail_0899F778(int *); void List_ClearNoFail_0899F7D8(int *); void List_ClearNoFail_0899F838(int *); void List_ClearNoFail_0899F898(int *); void List_ClearNoFail_0899F8F8(int *); void List_ClearNoFail_0899F958(int *); void List_ClearNoFail_0899F9B8(int *); void List_ClearNoFail_0899FA18(int *);
}

inline bool Bt(const int (*f)[3], int i, int n) { int w, k; Flag_Split(n, &w, &k); return (f[i][w] & (1 << k)) != 0; }
inline bool Any(BattleUnit *u) { int n = 0; for (int i = 0; i < 7; i++) if (Bt((const int (*)[3])((Fl *)u->effects), i, 0x18)) n++; return n > 0; }
inline int Cmd(Battle *b, int i) { int *p = b->actions; p += i; return *p; }
inline void Vis(Actor *a, unsigned char v) { a->resource.f1C0 = v; }
extern "C" void BattleUnit_SetState(BattleUnitView *s, int st, int arg)
{
    if (st < 0 || st >= 0x29) return;
    if ((st == 1 || st == 2) && (s->kind == 0x28 || s->kind == 0x27)) return;

    if (s->kind == 0x19 && s->master && s->master->kind == 6 && s->state == 0x1F) BattleUnit_Show((BattleUnitView *)s->master, 0, 0, 0);
    if (s->kind == 0x15 && s->state == 0x1F && s->foe) BattleUnit_ClearEvents(s->foe, 0);
    if (s->positionSaved && s->state != st && Battle_Get()) { (*(V *)&s->position) = (*(V *)&s->savedPosition); BattleUnit_SetTurnTarget(s, 1, 1); s->positionSaved = 0; }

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
        BattleUnit_SetTurnTarget(s, 0, 0);
        BattleUnit_Update(s);
    }
    if (s->kind == 0x12 && st == 0x1C) {
        Battle *b = Battle_Get();
        if (b) { int c = Cmd(b, b->actionIdx); if (c != 11 && c != 12) BattleUnit_Show(s, 0, 1, 0); }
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
    s->held = 0;
    Actor_SetSpeed(s->actor, 1.0f);
    switch (st) {
    case 1: case 2:
        s->moveTime = 0; s->moveLength = s->frames; (*(V *)&s->moveStart) = (*(V *)&s->position);
        if (s->state == 1) {
            if (!CharaId_HasAdvanceCam(s->kind)) { V p, h, n, d; V *w = &d, *pp = &p; BattleUnit_GetForward(s, w); Nrm(n, d); Mul(h, n, s->speed); Add(p, (*(V *)&s->position), h); (*(V *)&s->moveTarget) = p; }
            else BattleUnit_StartMotionCamera(s, 0x3EB);
        } else if (!CharaId_HasReturnCam(s->kind)) { V p, h, m, n, d; V *w = &d, *pp = &p; BattleUnit_GetForward(s, w); Nrm(n, d); m.x = -n.x; m.y = -n.y; m.z = -n.z; Mul(h, m, s->speed); Add(p, (*(V *)&s->position), h); (*(V *)&s->moveTarget) = p; }
    case 3: break;
    case 6: BattleUnit_DeleteEffects(s, 4); break;
    case 8: if (s->kind == 0x29) BattleUnit_CreateEffect(s, 0x336601E, 0, -1, 1, 4); break;
    }
    int ac = arg; if (ac == 0) ac = BattleUnit_PlayStateMotion(s, s->state);
    if (ac != 0x3E8) BattleUnit_PlayMotion(s, ac, 0);
    Vis(s->actor, 0);
    if (s->state >= 0x24 && s->state < 0x29) BattleUnit_Update(s);
    if (s->state == 4 && BattleUnit_IsServant(s) && !Any((BattleUnit *)s)) BattleUnit_PlayActionVoice(s, 7);
    else if (s->state == 7 && BattleUnit_IsServant(s)) BattleUnit_PlayVoice(s, 0x15, 0);
    else if (s->state == 6) BattleUnit_PlayVoice(s, 9, 0);
    if (s->state == 4 || s->state == 5) Actor_SetBlinkMode(s->actor, 1);
    else if (s->lastState == 4 || s->state == 5) { if (Battle_Get()) Actor_SetBlinkMode(s->actor, 2); else Actor_SetBlinkMode(s->actor, 0); }
}
