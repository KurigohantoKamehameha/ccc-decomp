#include "game/actor_funcs.h"
#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/layout.h"
#include "game/vec_ops.h"

inline void Mul(Pos3W &o, const Pos3W &a, float k)
{
    const Pos3W *q = &a;
    Pos3W r;
    Vfpu_Vec3Scale(&r, q, k);
    Copy(o, r);
}

struct Fl {
    int w[3];
};

struct BattleUnitView : BattleUnit {
    void Up()
    {
        int *p = &houguUses;
        *p = *p + 1;
    }

    void PutPos(Pos3W *r) const
    {
        r->x = position.x;
        r->y = position.y;
        r->z = position.z;
    }
};

extern "C" {
void BattleUnit_Show(BattleUnitView *, int, int, int);
void BattleUnit_ClearEvents(void *, int);
void BattleUnit_SetTurnTarget(BattleUnitView *, int, int);
void Layout_PlayMotion(void *, int, int, int);
void BattleUnit_Update(BattleUnitView *);
int CharaId_HasAdvanceCam(int);
int CharaId_HasReturnCam(int);
void BattleUnit_GetForward(BattleUnitView *, Pos3W *);
void BattleUnit_StartMotionCamera(BattleUnitView *, int);
void BattleUnit_DeleteEffects(BattleUnitView *, int);
void BattleUnit_CreateEffect(BattleUnitView *, int, int, int, int, int);
int BattleUnit_PlayStateMotion(BattleUnitView *, int);
void BattleUnit_PlayMotion(BattleUnitView *, int, int);
int BattleUnit_IsServant(BattleUnitView *);
int BattleUnit_PlayActionVoice(BattleUnitView *, int);
void BattleUnit_PlayVoice(BattleUnitView *, int, int);
void Flag_Split(int, int *, int *);
void List_ClearNoFail_0899EFF8(int *);
void List_ClearNoFail_0899FA78(int *);
void List_ClearNoFail_0899F058(int *);
void List_ClearNoFail_0899F0B8(int *);
void List_ClearNoFail_0899F118(int *);
void List_ClearNoFail_0899F178(int *);
void List_ClearNoFail_0899F1D8(int *);
void List_ClearNoFail_0899F238(int *);
void List_ClearNoFail_0899F298(int *);
void List_ClearNoFail_0899F2F8(int *);
void List_ClearNoFail_0899F358(int *);
void List_ClearNoFail_0899F3B8(int *);
void List_ClearNoFail_0899F418(int *);
void List_ClearNoFail_0899F478(int *);
void List_ClearNoFail_0899F4D8(int *);
void List_ClearNoFail_0899F538(int *);
void List_ClearNoFail_0899F598(int *);
void List_ClearNoFail_0899F5F8(int *);
void List_ClearNoFail_0899F658(int *);
void List_ClearNoFail_0899F6B8(int *);
void List_ClearNoFail_0899F718(int *);
void List_ClearNoFail_0899F778(int *);
void List_ClearNoFail_0899F7D8(int *);
void List_ClearNoFail_0899F838(int *);
void List_ClearNoFail_0899F898(int *);
void List_ClearNoFail_0899F8F8(int *);
void List_ClearNoFail_0899F958(int *);
void List_ClearNoFail_0899F9B8(int *);
void List_ClearNoFail_0899FA18(int *);
}

inline bool Bt(const int (*f)[3], int i, int n)
{
    int w, k;
    Flag_Split(n, &w, &k);
    return (f[i][w] & (1 << k)) != 0;
}

inline bool Any(BattleUnit *u)
{
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (Bt((const int (*)[3])((Fl *)u->effects), i, 0x18))
            n++;
    return n > 0;
}

inline int Cmd(Battle *b, int i)
{
    int *p = b->actions;
    p += i;
    return *p;
}

inline void Vis(Actor *a, unsigned char v)
{
    a->model.motionPaused = v;
}

extern "C" void BattleUnit_SetState(BattleUnitView *unit, int st, int arg)
{
    if (st < 0 || st >= 0x29)
        return;
    if ((st == 1 || st == 2) && (unit->kind == 0x28 || unit->kind == 0x27))
        return;

    if (unit->kind == 0x19 && unit->master && unit->master->kind == 6 && unit->state == 0x1F)
        BattleUnit_Show((BattleUnitView *)unit->master, 0, 0, 0);
    if (unit->kind == 0x15 && unit->state == 0x1F && unit->foe)
        BattleUnit_ClearEvents(unit->foe, 0);
    if (unit->positionSaved && unit->state != st && Battle_Get()) {
        (*(Pos3W *)&unit->position) = (*(Pos3W *)&unit->savedPosition);
        BattleUnit_SetTurnTarget(unit, 1, 1);
        unit->positionSaved = 0;
    }

    int hit = 0;
    if (st == 0x1F) {
        int k = unit->kind, cur = unit->state;
        if (k == 0x11 || k == 0x13 || k == 0x15 || k == 0x16 || k == 0x23 || k == 0x27 || k == 0x20 || k == 0x22 ||
            k == 0x28 || k == 0x29 || k == 0x24 || k == 0x25 || k == 0x14 || k == 0x26 || k == 0x12 || k == 0x21 ||
            k == 0x2D)
            hit = 1;
        if (cur != st)
            (*(int *)((char *)unit + 0x12A0))++;
    }
    if ((unit->kind == 0x12 || unit->kind == 0x21) && st == 0x1F && unit->state != st)
        Layout_PlayMotion((int *)unit->layout, 0, 1, 0);
    if ((unit->kind == 0x12 || unit->kind == 0x21) && (st == 0x1D))
        hit = 1;
    if ((unit->kind == 0x24) && (st == 0x18 || st == 0x1A))
        hit = 1;
    if ((unit->kind == 0x25) && (st == 0x18 || st == 0x1A))
        hit = 1;
    if ((unit->kind == 0x26) && (st == 0x18 || st == 0x1A))
        hit = 1;
    if ((unit->kind == 0x13) && (st == 0x1C))
        hit = 1;
    if ((unit->kind == 0x14) && (st == 0x18))
        hit = 1;
    if ((unit->kind == 0x22) && (st == 0x18 || st == 0x19))
        hit = 1;
    if ((unit->kind == 0x23) && (st == 0x14 || st == 0x15 || st == 0x18 || st == 0x19 || st == 0x1A))
        hit = 1;
    if ((unit->kind == 0x27 || unit->kind == 0x20) && (st == 0x18 || st == 0x1A))
        hit = 1;
    if ((unit->kind == 0x29) && (st == 0x19))
        hit = 1;
    if ((unit->kind == 0x28) && (st == 0x18 || st == 0x19 || st == 0x1A))
        hit = 1;
    if ((unit->kind == 0x10) && (st == 0x19))
        hit = 1;
    if ((unit->kind == 0x61 || unit->kind == 0x62 || unit->kind == 0x63 || unit->kind == 0x64 || unit->kind == 0x65) &&
        (st == 0x18))
        hit = 1;
    if ((unit->kind == 0x11) && (st == 0x1A || st == 0x1B))
        hit = 1;
    if (hit && !unit->positionSaved) {
        Pos3W t, z;
        Pos3W *pt = &t, *pz = &z;
        unit->positionSaved = 1;
        unit->PutPos(&t);
        (*(Pos3W *)&unit->savedPosition) = t;
        z.x = 0.0f;
        z.y = 0.0f;
        z.z = 0.0f;
        (*(Pos3W *)&unit->position) = z;
        t.x = 0.0f;
        t.y = 0.0f;
        t.z = 0.0f;
        (*(Pos3W *)(Pos3W *)&unit->rotation) = t;
        Actor_SetRotationVec(unit->actor, (Pos3W *)&unit->rotation);
        BattleUnit_SetTurnTarget(unit, 0, 0);
        BattleUnit_Update(unit);
    }
    if (unit->kind == 0x12 && st == 0x1C) {
        Battle *b = Battle_Get();
        if (b) {
            int c = Cmd(b, b->actionIdx);
            if (c != 11 && c != 12)
                BattleUnit_Show(unit, 0, 1, 0);
        }
    }
    if (!(unit->state >= 0x24 && unit->state < 0x29))
        unit->lastState = unit->state;
    unit->state = st;
    unit->frame = 0;
    List_ClearNoFail_0899EFF8(&unit->pendingEntries);
    List_ClearNoFail_0899FA78(&unit->messages);
    List_ClearNoFail_0899F058(&unit->cameraEvents);
    List_ClearNoFail_0899F0B8(&unit->events11DC);
    List_ClearNoFail_0899F118(&unit->events11E0);
    List_ClearNoFail_0899F178(&unit->events11E8);
    List_ClearNoFail_0899F1D8(&unit->events11EC);
    List_ClearNoFail_0899F238(&unit->effectEvents);
    List_ClearNoFail_0899F298(&unit->events11F4);
    List_ClearNoFail_0899F2F8(&unit->events11F8);
    List_ClearNoFail_0899F358(&unit->events11FC);
    List_ClearNoFail_0899F3B8(&unit->events1200);
    List_ClearNoFail_0899F418(&unit->handEvents);
    List_ClearNoFail_0899F478(&unit->weaponEvents);
    List_ClearNoFail_0899F4D8(&unit->events120C);
    List_ClearNoFail_0899F538(&unit->events1210);
    List_ClearNoFail_0899F598(&unit->events1214);
    List_ClearNoFail_0899F5F8(&unit->events1218);
    List_ClearNoFail_0899F658(&unit->events121C);
    List_ClearNoFail_0899F6B8(&unit->events1220);
    List_ClearNoFail_0899F718(&unit->events1224);
    List_ClearNoFail_0899F778(&unit->events1228);
    List_ClearNoFail_0899F7D8(&unit->events122C);
    List_ClearNoFail_0899F838(&unit->moveEvents);
    List_ClearNoFail_0899F898(&unit->events1234);
    List_ClearNoFail_0899F8F8(&unit->events1238);
    List_ClearNoFail_0899F958(&unit->events123C);
    List_ClearNoFail_0899F9B8(&unit->textEvents);
    List_ClearNoFail_0899FA18(&unit->events1244);
    unit->held = 0;
    Actor_SetSpeed(unit->actor, 1.0f);
    switch (st) {
    case 1:
    case 2:
        unit->moveTime = 0;
        unit->moveLength = unit->frames;
        (*(Pos3W *)&unit->moveStart) = (*(Pos3W *)&unit->position);
        if (unit->state == 1) {
            if (!CharaId_HasAdvanceCam(unit->kind)) {
                Pos3W p, h, n, d;
                Pos3W *w = &d, *pp = &p;
                BattleUnit_GetForward(unit, w);
                Normalize(n, d);
                Mul(h, n, unit->speed);
                Add(p, (*(Pos3W *)&unit->position), h);
                (*(Pos3W *)&unit->moveTarget) = p;
            } else
                BattleUnit_StartMotionCamera(unit, 0x3EB);
        } else if (!CharaId_HasReturnCam(unit->kind)) {
            Pos3W p, h, m, n, d;
            Pos3W *w = &d, *pp = &p;
            BattleUnit_GetForward(unit, w);
            Normalize(n, d);
            m.x = -n.x;
            m.y = -n.y;
            m.z = -n.z;
            Mul(h, m, unit->speed);
            Add(p, (*(Pos3W *)&unit->position), h);
            (*(Pos3W *)&unit->moveTarget) = p;
        }
    case 3:
        break;
    case 6:
        BattleUnit_DeleteEffects(unit, 4);
        break;
    case 8:
        if (unit->kind == 0x29)
            BattleUnit_CreateEffect(unit, 0x336601E, 0, -1, 1, 4);
        break;
    }
    int ac = arg;
    if (ac == 0)
        ac = BattleUnit_PlayStateMotion(unit, unit->state);
    if (ac != 0x3E8)
        BattleUnit_PlayMotion(unit, ac, 0);
    Vis(unit->actor, 0);
    if (unit->state >= 0x24 && unit->state < 0x29)
        BattleUnit_Update(unit);
    if (unit->state == 4 && BattleUnit_IsServant(unit) && !Any((BattleUnit *)unit))
        BattleUnit_PlayActionVoice(unit, 7);
    else if (unit->state == 7 && BattleUnit_IsServant(unit))
        BattleUnit_PlayVoice(unit, 0x15, 0);
    else if (unit->state == 6)
        BattleUnit_PlayVoice(unit, 9, 0);
    if (unit->state == 4 || unit->state == 5)
        Actor_SetBlinkMode(unit->actor, 1);
    else if (unit->lastState == 4 || unit->state == 5) {
        if (Battle_Get())
            Actor_SetBlinkMode(unit->actor, 2);
        else
            Actor_SetBlinkMode(unit->actor, 0);
    }
}
