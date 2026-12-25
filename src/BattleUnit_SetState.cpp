#include "game/actor_funcs.h"
#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/layout.h"
#include "game/vec_ops.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/flag_funcs.h"
#include "game/layout_funcs.h"
#include "game/list_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/chara_ids.h"

using namespace vec_ops;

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
int CharaId_HasAdvanceCam(int);
int CharaId_HasReturnCam(int);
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

void BattleUnit_SetState(BattleUnitView *unit, int st, int arg)
{
    if (st < 0 || st >= 0x29)
        return;
    if ((st == 1 || st == 2) && (unit->kind == CHARA_KIARA || unit->kind == CHARA_BB))
        return;

    if (unit->kind == 0x19 && unit->master && unit->master->kind == 6 && unit->state == 0x1F)
        BattleUnit_Show((BattleUnitView *)unit->master, 0, 0, 0);
    if (unit->kind == CHARA_CU_CHULAINN && unit->state == 0x1F && unit->foe)
        BattleUnit_ClearEvents(unit->foe, 0);
    if (unit->positionSaved && unit->state != st && Battle_Get()) {
        (*(Pos3W *)&unit->position) = (*(Pos3W *)&unit->savedPosition);
        BattleUnit_SetTurnTarget(unit, 1, 1);
        unit->positionSaved = 0;
    }

    int hit = 0;
    if (st == 0x1F) {
        int k = unit->kind, cur = unit->state;
        if (k == CHARA_SABER || k == CHARA_CASTER || k == CHARA_CU_CHULAINN || k == 0x16 || k == CHARA_MELTLILITH || k == CHARA_BB || k == CHARA_BB_MOONCANCER || k == CHARA_PASSIONLIP ||
            k == CHARA_KIARA || k == CHARA_KARNA || k == CHARA_ELIZABETH || k == CHARA_ELIZABETH_2 || k == CHARA_GILGAMESH || k == CHARA_ELIZABETH_PARTNER || k == CHARA_ARCHER || k == CHARA_ARCHER_3 ||
            k == CHARA_CASTER_3)
            hit = 1;
        if (cur != st)
            (*(int *)((char *)unit + 0x12A0))++;
    }
    if ((unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3) && st == 0x1F && unit->state != st)
        Layout_PlayMotion((Layout *)((int *)unit->layout), 0, 1, 0);
    if ((unit->kind == CHARA_ARCHER || unit->kind == CHARA_ARCHER_3) && (st == 0x1D))
        hit = 1;
    if ((unit->kind == CHARA_ELIZABETH) && (st == 0x18 || st == 0x1A))
        hit = 1;
    if ((unit->kind == CHARA_ELIZABETH_2) && (st == 0x18 || st == 0x1A))
        hit = 1;
    if ((unit->kind == CHARA_ELIZABETH_PARTNER) && (st == 0x18 || st == 0x1A))
        hit = 1;
    if ((unit->kind == CHARA_CASTER) && (st == 0x1C))
        hit = 1;
    if ((unit->kind == CHARA_GILGAMESH) && (st == 0x18))
        hit = 1;
    if ((unit->kind == CHARA_PASSIONLIP) && (st == 0x18 || st == 0x19))
        hit = 1;
    if ((unit->kind == CHARA_MELTLILITH) && (st == 0x14 || st == 0x15 || st == 0x18 || st == 0x19 || st == 0x1A))
        hit = 1;
    if ((unit->kind == CHARA_BB || unit->kind == CHARA_BB_MOONCANCER) && (st == 0x18 || st == 0x1A))
        hit = 1;
    if ((unit->kind == CHARA_KARNA) && (st == 0x19))
        hit = 1;
    if ((unit->kind == CHARA_KIARA) && (st == 0x18 || st == 0x19 || st == 0x1A))
        hit = 1;
    if ((unit->kind == 0x10) && (st == 0x19))
        hit = 1;
    if ((unit->kind == 0x61 || unit->kind == 0x62 || unit->kind == 0x63 || unit->kind == 0x64 || unit->kind == 0x65) &&
        (st == 0x18))
        hit = 1;
    if ((unit->kind == CHARA_SABER) && (st == 0x1A || st == 0x1B))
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
    if (unit->kind == CHARA_ARCHER && st == 0x1C) {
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
    List_ClearNoFail_0899EFF8((ListHead *)&unit->pendingEntries);
    List_ClearNoFail_0899FA78((ListHead *)&unit->messages);
    List_ClearNoFail_0899F058((ListHead *)&unit->cameraEvents);
    List_ClearNoFail_0899F0B8((ListHead *)&unit->events11DC);
    List_ClearNoFail_0899F118((ListHead *)&unit->events11E0);
    List_ClearNoFail_0899F178((ListHead *)&unit->events11E8);
    List_ClearNoFail_0899F1D8((ListHead *)&unit->events11EC);
    List_ClearNoFail_0899F238((ListHead *)&unit->effectEvents);
    List_ClearNoFail_0899F298((ListHead *)&unit->events11F4);
    List_ClearNoFail_0899F2F8((ListHead *)&unit->events11F8);
    List_ClearNoFail_0899F358((ListHead *)&unit->events11FC);
    List_ClearNoFail_0899F3B8((ListHead *)&unit->events1200);
    List_ClearNoFail_0899F418((ListHead *)&unit->handEvents);
    List_ClearNoFail_0899F478((ListHead *)&unit->weaponEvents);
    List_ClearNoFail_0899F4D8((ListHead *)&unit->events120C);
    List_ClearNoFail_0899F538((ListHead *)&unit->events1210);
    List_ClearNoFail_0899F598((ListHead *)&unit->events1214);
    List_ClearNoFail_0899F5F8((ListHead *)&unit->events1218);
    List_ClearNoFail_0899F658((ListHead *)&unit->events121C);
    List_ClearNoFail_0899F6B8((ListHead *)&unit->events1220);
    List_ClearNoFail_0899F718((ListHead *)&unit->events1224);
    List_ClearNoFail_0899F778((ListHead *)&unit->events1228);
    List_ClearNoFail_0899F7D8((ListHead *)&unit->events122C);
    List_ClearNoFail_0899F838((ListHead *)&unit->moveEvents);
    List_ClearNoFail_0899F898((ListHead *)&unit->events1234);
    List_ClearNoFail_0899F8F8((ListHead *)&unit->events1238);
    List_ClearNoFail_0899F958((ListHead *)&unit->events123C);
    List_ClearNoFail_0899F9B8((ListHead *)&unit->textEvents);
    List_ClearNoFail_0899FA18((ListHead *)&unit->events1244);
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
                BattleUnit_GetForward(unit, (Vec3 *)w);
                Normalize(n, d);
                Mul(h, n, unit->speed);
                Add(p, (*(Pos3W *)&unit->position), h);
                (*(Pos3W *)&unit->moveTarget) = p;
            } else
                BattleUnit_StartMotionCamera(unit, 0x3EB);
        } else if (!CharaId_HasReturnCam(unit->kind)) {
            Pos3W p, h, m, n, d;
            Pos3W *w = &d, *pp = &p;
            BattleUnit_GetForward(unit, (Vec3 *)w);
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
        BattleUnit_DeleteEffects((EventState *)unit, 4);
        break;
    case 8:
        if (unit->kind == CHARA_KARNA)
            BattleUnit_CreateEffect((EventState *)unit, 0x336601E, 0, -1, 1, 4);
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
