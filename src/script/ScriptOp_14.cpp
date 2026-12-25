#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/chara_funcs.h"
#include "game/vec.h"
#include "game/script.h"
#include "game/script_state.h"
#include "game/actor_funcs.h"
#include "game/battle_prop_funcs.h"
#include "game/battle_funcs.h"
#include "game/script_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/script_op_funcs.h"
#include "game/libc_funcs.h"
#include "game/camera_globals.h"

typedef struct Obj1128 {
    char p[0x7C];
    Script *subs;
} Obj1128;

extern char D_08A1ED28[1], D_08A1ED3C[1];
extern "C" void BattleUnit_SetState(BattleUnit *u, int a, int b);
extern "C" int BattleUnit_IsStateDone(BattleUnit *u);
extern "C" void BattleUnit_SetTurnTarget(BattleUnit *u, int a, unsigned char b);
extern "C" void BattleUnit_StartTurn(BattleUnit *u, int a, unsigned char b, int c);
extern "C" int BattleUnit_IsTurning(BattleUnit *u);
extern "C" void BattleUnit_QueueHit(BattleUnit *u, int a, int b, int c, int d, int e, int f, int g, int h);
extern "C" void BattleUnit_StartFade(BattleUnit *u, unsigned char a, int b);
extern "C" void BattleUnit_StartFadeOnDeath(BattleUnit *u, unsigned char a, int b);
extern "C" void BattleUnit_QueueShot(BattleUnit *u, int a, int b, int c, int d, int e);
extern "C" void BattleUnit_StartShot(BattleUnit *u, int a, int b, int c, int d);
extern "C" void BattleUnit_QueueShow(BattleUnit *u, int a, unsigned char b, int c, int d);
extern "C" void BattleUnit_Show(BattleUnit *u, unsigned char a, int b, int c);
extern "C" void BattleUnit_QueueFreeze(BattleUnit *u, int a, int b, int c);
extern "C" void BattleUnit_StartFreeze(BattleUnit *u, int a, int b);
extern "C" void BattleUnit_QueueShake(BattleUnit *u, int a, int b, int c, float f, float g, int d);
extern "C" void BattleUnit_StartShake(BattleUnit *u, int a, int b, float f, float g, int c);
extern "C" void BattleUnit_QueueSlow(BattleUnit *u, int a, int b, int c, int d);
extern "C" void BattleUnit_StartSlow(BattleUnit *u, int a, int b, int c);
extern "C" void BattleUnit_QueueEffect(BattleUnit *u, int a, int b, int c, int d, int e, int f, int g);
extern "C" void BattleUnit_StartEffect(BattleUnit *u, int a, int b, int c, int d, int e);
extern "C" void BattleUnit_QueueSkillHit(BattleUnit *u, int a, int b, int c, int d, int e, int f, unsigned char g);
extern "C" void BattleUnit_QueueRoll(BattleUnit *u, int a, float f, int b, int c);
extern "C" void BattleUnit_StartRoll(BattleUnit *u, float f, int a, int b);
extern "C" void BattleUnit_QueueFov(BattleUnit *u, int a, float f, int b, int c);
extern "C" void BattleUnit_StartFov(BattleUnit *u, float f, int a, int b);
extern "C" void BattleUnit_QueueHands(BattleUnit *u, int a, int b, int c, int d);
extern "C" void BattleUnit_QueueWeapon(BattleUnit *u, int a, int b, int c, int d);
extern "C" void BattleUnit_QueueFace(BattleUnit *u, int a, int b, int c);
extern "C" void BattleUnit_QueueBlink(BattleUnit *u, int a, int b, int c);
extern "C" void BattleUnit_QueueDamageNumber(BattleUnit *u, int a, int b, int c, int d, int e);
extern "C" void BattleUnit_ShowDamageNumber(BattleUnit *u, int a, int b, int c, int d);
extern "C" void BattleUnit_QueueField(BattleUnit *u, int a, int b, int c);
extern "C" void BattleUnit_ChangeField(BattleUnit *u, int a, int b);
extern "C" void BattleUnit_QueueScreenFade(BattleUnit *u, int a, int b, int c, int d, int e, int f);
extern "C" void BattleUnit_StartScreenFade(BattleUnit *u, int a, int b, int c, int d, int e);
extern "C" void BattleUnit_RequestHougu(BattleUnit *u);
extern "C" int BattleUnit_UpdateHouguLoad(BattleUnit *u);
extern "C" void BattleUnit_ReleaseHougu(BattleUnit *u);
extern "C" void BattleUnit_QueueHold(BattleUnit *u, int a, int b, int c, int d);
extern "C" void BattleUnit_Hold(BattleUnit *u, int a, int b, int c);
extern "C" void BattleUnit_QueueFieldFade(BattleUnit *u, int a, int b, int c, int d);
extern "C" void BattleUnit_StartFieldFade(BattleUnit *u, int a, int b, int c);
extern "C" void BattleUnit_QueueFade(BattleUnit *u, int a, int b, int c, int d);
extern "C" void BattleUnit_FadeIf(BattleUnit *u, int a, int b, int c);
extern "C" void BattleUnit_QueueActionVoice(BattleUnit *u, int a, int b, int c);
extern "C" void BattleUnit_ActionVoiceIf(BattleUnit *u, int a, int b);
extern "C" void BattleUnit_PlayVoice(BattleUnit *u, int a, int b);
extern "C" void BattleUnit_QueueMove(BattleUnit *u, int a, int b, int c, int d, float f, float g, float h);
extern "C" void BattleUnit_MoveTo(BattleUnit *u, int a, int b, int c, float f, float g, float h);
extern "C" int BattleUnit_IsGroup65Or74Or7E(BattleUnit *u);
extern "C" void BattleUnit_QueueNear(BattleUnit *u, int a, float f, int b);
extern "C" void BattleUnit_QueueFar(BattleUnit *u, int a, float f, int b);
extern "C" void BattleUnit_SetZoom(BattleUnit *u, int a, float f, int b, int c);
extern "C" void BattleUnit_QueueZoom(BattleUnit *u, int a, int b, float f, int c, int d);
extern "C" void BattleUnit_SetShift(BattleUnit *u, int a, int b, int c, int d);
extern "C" void BattleUnit_QueueShift(BattleUnit *u, int a, int b, int c, int d, int e);
extern "C" void BattleUnit_SetBloom(BattleUnit *u, int a, int b, int c, int d, int e);
extern "C" void BattleUnit_QueueBloom(BattleUnit *u, int a, int b, int c, int d, int e, int f);
extern "C" void BattleUnit_QueueEffectAt(BattleUnit *u, int a, int b, int c, int d, float f, float g, float h);
extern "C" void BattleUnit_StartEffectAt(BattleUnit *u, int a, int b, int c, float f, float g, float h);
extern "C" void BattleUnit_PlayMotion(BattleUnit *u, int a, int b);
extern "C" int BattleUnit_IsMotionDone(BattleUnit *u);
extern "C" void BattleUnit_QueueText(BattleUnit *u, int a, int *name, int b, int c);
extern "C" void BattleUnit_LoadPropPair(BattleUnit *u, char *a, char *b);
extern "C" void BattleUnit_DeleteProp(BattleUnit *u);
extern "C" void BattleUnit_QueuePropShow(BattleUnit *u, int a, unsigned char b, int c, int d);
extern "C" void BattleUnit_ShowProp(BattleUnit *u, unsigned char a, int b, int c);
extern "C" void BattleUnit_DeleteEffectById(BattleUnit *u, int a);
extern "C" void BattleUnit_QueueEffectDelete(BattleUnit *u, int a, int b, int c, int d);

struct Rng {
    unsigned int script;

    Rng() : script(rand()) {}

    unsigned short next()
    {
        script = script * 0x343FD + 0x269EC3;
        return (script >> 16) & 0x7FFF;
    }
};

#define F(k) (((float *)script->pc)[k])

inline BattleUnit *UnitAt(Battle *b, int i)
{
    if (i < 0 || i > 3)
        return 0;
    BattleUnit **t = ((BattleUnit **)b->units);
    t += i;
    return *t;
}

int *ScriptOp_14(Script *script)
{
    int *a;
    int *b;
    int *c;
    int *d;
    int *e;
    int *f;
    int *g;
    int idx = script->owner->vars ? *script->owner->vars : 0;
    BattleUnit *u = 0;
    Battle *bt = Battle_Get();
    if (bt)
        u = UnitAt(bt, idx);
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0: {
        Vec3WA v;
        v.x = ((float *)script->pc)[1];
        v.y = ((float *)script->pc)[2];
        v.z = ((float *)script->pc)[3];
        u->position = v;
        script->pc += 4;
        break;
    }
    case 1:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        BattleUnit_SetState(u, *a, 0);
        break;
    case 2:
        if (!BattleUnit_IsStateDone(u))
            return 0;
        script->pc += 1;
        break;
    case 3:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_SetTurnTarget(u, *a, *b != 0);
        break;
    case 4: {
        int *p = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = p;
        BattleUnit_StartTurn(u, *a, *b != 0, *p);
        script->pc += 1;
        break;
    }
    case 5: {
        Vec3WA v;
        v.x = ((float *)script->pc)[1];
        v.y = ((float *)script->pc)[2];
        v.z = ((float *)script->pc)[3];
        u->turnPoint = v;
        script->pc += 4;
        break;
    }
    case 6:
        if (BattleUnit_IsTurning(u))
            return 0;
        script->pc += 1;
        break;
    case 10: {
        int x1 = Script_Arg(script, script->pc[1]);
        int x2 = Script_Arg(script, script->pc[2]);
        int x3 = Script_Arg(script, script->pc[3]);
        int x4 = Script_Arg(script, script->pc[4]);
        int x5 = Script_Arg(script, script->pc[5]);
        int x6 = Script_Arg(script, script->pc[6]);
        int x7 = Script_Arg(script, script->pc[7]);
        BattleUnit_QueueHit(u, x1, x2, x3, x4, x5, x6, x7, Script_Arg(script, script->pc[8]));
        script->pc += 9;
        break;
    }
    case 11:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        int ol2282 = *a;
        u->actionFlags |= ol2282;
        break;
    case 12:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        BattleUnit_StartFade(u, 1, *a);
        break;
    case 13:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        BattleUnit_StartFade(u, 0, *a);
        break;
    case 14:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        BattleUnit_StartFadeOnDeath(u, 0, *a);
        break;
    case 30:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueShot(u, *a, *b, *c, *d, 0);
        break;
    case 31:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_StartShot(u, *a, *b, 0, 0);
        break;
    case 32:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueShow(u, *a, 0 != *b, *c, *d);
        break;
    case 33:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        int ol65806 = *a;
        BattleUnit_Show(u, 0 != ol65806, *b, 0);
        break;
    case 34:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        BattleUnit_QueueFreeze(u, *a, *b, *c);
        break;
    case 35:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        BattleUnit_StartFreeze(u, *a, 0);
        break;
    case 36:
        BattleUnit_QueueShake(u, script->pc[1], script->pc[2], script->pc[3], F(4), F(5), script->pc[6]);
        script->pc += 7;
        break;
    case 37:
        BattleUnit_StartShake(u, script->pc[1], script->pc[2], F(3), F(4), script->pc[5]);
        script->pc += 6;
        break;
    case 38:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueSlow(u, *a, *b, *c, *d);
        break;
    case 39:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_StartSlow(u, *a, *b, 0);
        break;
    case 40:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        script->pc = Script_ReadOperand(script, script->pc, &e);
        script->pc = Script_ReadOperand(script, script->pc, &f);
        script->pc = Script_ReadOperand(script, script->pc, &g);
        BattleUnit_QueueEffect(u, *a, *b, *c, *d, *e, *f, *g);
        break;
    case 41:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        script->pc = Script_ReadOperand(script, script->pc, &e);
        if (*e == 0)
            BattleUnit_StartEffect(u, *a, *b, *c, *d, 0);
        else if (*e == 1 && u->foe)
            BattleUnit_StartEffect(u->foe, *a, *b, *c, *d, 0);
        else if (*e == 2 && u->master)
            BattleUnit_StartEffect(u->master, *a, *b, *c, *d, 0);
        break;
    case 170:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (*b == 0) {
            BattleUnit_DeleteEffectById(u, *a);
        } else if (1 == *b && u->foe)
            BattleUnit_DeleteEffectById(u->foe, *a);
        else if (*b == 2 && u->master)
            BattleUnit_DeleteEffectById(u->master, *a);
        break;
    case 171:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueEffectDelete(u, *a, *b, *c, *d);
        break;
    case 42: {
        int x1 = Script_Arg(script, script->pc[1]);
        int x2 = Script_Arg(script, script->pc[2]);
        int x3 = Script_Arg(script, script->pc[3]);
        int x4 = Script_Arg(script, script->pc[4]);
        int x5 = Script_Arg(script, script->pc[5]);
        int x6 = Script_Arg(script, script->pc[6]);
        int x7 = Script_Arg(script, script->pc[7]);
        BattleUnit_QueueSkillHit(u, x1, x2, x3, x4, x5, x6, x7 != 0);
        script->pc += 8;
        break;
    }
    case 43:
        script->pc += 1;
        break;
    case 44:
        BattleUnit_QueueRoll(u, script->pc[1], F(2), script->pc[3], script->pc[4]);
        script->pc += 5;
        break;
    case 45:
        BattleUnit_StartRoll(u, F(1), script->pc[2], 0);
        script->pc += 3;
        break;
    case 46:
        BattleUnit_QueueFov(u, script->pc[1], F(2), script->pc[3], script->pc[4]);
        script->pc += 5;
        break;
    case 47:
        BattleUnit_StartFov(u, F(1), script->pc[2], 0);
        script->pc += 3;
        break;
    case 50:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Actor_SetHands(u->actor, *a, *b, 0);
        break;
    case 51:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Actor_ShowWeapon(u->actor, *a, *b);
        break;
    case 52:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Actor_SelectFace(u->actor, *a);
        break;
    case 53:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Actor_SetBlinkMode(u->actor, *a);
        break;
    case 54:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueHands(u, *a, *b, *c, *d);
        break;
    case 55:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueWeapon(u, *a, *b, *c, *d);
        break;
    case 56:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        BattleUnit_QueueFace(u, *a, *b, *c);
        break;
    case 57:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        int ol88719 = *a;
        BattleUnit_QueueBlink(u, ol88719, *b, *c);
        break;
    case 58:
        if (bt)
            script->res2 = Battle_GetChain(bt);
        script->pc += 1;
        break;
    case 59:
        if (bt != 0) {
            int v = 0;
            bool neg;
            if (u->side < 2) {
                BattleSide *sd = bt->side;
                v = sd[u->side].chainCount;
            }
            v = v - 1;
            neg = v < 0;
            if (neg)
                v = 0;
            script->res2 = v % 3;
        } else {
            script->res2 = 0;
        }
        script->pc += 1;
        break;
    case 60:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueShot(u, *a, *b, *c, *d, 1);
        break;
    case 61:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_StartShot(u, *a, *b, 0, 1);
        break;
    case 62: {
        int x1 = Script_Arg(script, script->pc[1]);
        int x2 = Script_Arg(script, script->pc[2]);
        int x3 = Script_Arg(script, script->pc[3]);
        int x4 = Script_Arg(script, script->pc[4]);
        int x5 = Script_Arg(script, script->pc[5]);
        BattleUnit_QueueDamageNumber(u, x1, x2, x3, x4, x5);
        script->pc += 6;
        break;
    }
    case 63: {
        int x1 = Script_Arg(script, script->pc[1]);
        int x2 = Script_Arg(script, script->pc[2]);
        int x3 = Script_Arg(script, script->pc[3]);
        BattleUnit_ShowDamageNumber(u, x1, x2, x3, 0);
        script->pc += 4;
        break;
    }
    case 64: {
        int x1 = Script_Arg(script, script->pc[1]);
        int x2 = Script_Arg(script, script->pc[2]);
        int x3 = Script_Arg(script, script->pc[3]);
        BattleUnit_QueueField(u, x1, x2, x3);
        script->pc += 4;
        break;
    }
    case 65:
        BattleUnit_ChangeField(u, Script_Arg(script, script->pc[1]), 0);
        script->pc += 2;
        break;
    case 66: {
        int x1 = Script_Arg(script, script->pc[1]);
        int x2 = Script_Arg(script, script->pc[2]);
        int x3 = Script_Arg(script, script->pc[3]);
        int x4 = Script_Arg(script, script->pc[4]);
        int x5 = Script_Arg(script, script->pc[5]);
        int x6 = Script_Arg(script, script->pc[6]);
        BattleUnit_QueueScreenFade(u, x1, x2, x3, x4, x5, x6);
        script->pc += 7;
        break;
    }
    case 67: {
        int x1 = Script_Arg(script, script->pc[1]);
        int x2 = Script_Arg(script, script->pc[2]);
        int x3 = Script_Arg(script, script->pc[3]);
        int x4 = Script_Arg(script, script->pc[4]);
        BattleUnit_StartScreenFade(u, x1, x2, x3, x4, 0);
        script->pc += 5;
        break;
    }
    case 68:
        BattleUnit_RequestHougu(u);
        script->pc += 1;
        break;
    case 69:
        if (!BattleUnit_UpdateHouguLoad(u))
            return 0;
        script->pc += 1;
        break;
    case 70:
        BattleUnit_ReleaseHougu(u);
        script->pc += 1;
        break;
    case 71:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueHold(u, *a, *b, *c, *d);
        break;
    case 72:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_Hold(u, *a, *b, 0);
        break;
    case 73:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueFieldFade(u, *a, *c, *b, *d);
        break;
    case 74:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_StartFieldFade(u, *b, *a, 0);
        break;
    case 75:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueFade(u, *a, *c, *b, *d);
        break;
    case 76:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_FadeIf(u, *a, *b, 0);
        break;
    case 77:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        BattleUnit_QueueActionVoice(u, *a, *b, *c);
        break;
    case 78:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        BattleUnit_ActionVoiceIf(u, *a, 0);
        break;
    case 79:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        BattleUnit_PlayVoice(u, *a, 0);
        break;
    case 80: {
        int x1 = Script_Arg(script, script->pc[1]);
        int x2 = Script_Arg(script, script->pc[2]);
        int x3 = Script_Arg(script, script->pc[3]);
        float f0;
        f0 = F(4);
        float f1 = F(5);
        float f2 = F(6);
        int x4 = Script_Arg(script, script->pc[7]);
        BattleUnit_QueueMove(u, x1, x2, x3, x4, f0, f1, f2);
        script->pc += 8;
        break;
    }
    case 81: {
        int x1 = Script_Arg(script, script->pc[1]);
        int x2 = Script_Arg(script, script->pc[2]);
        BattleUnit_MoveTo(u, x1, x2, 0, F(3), F(4), F(5));
        script->pc += 6;
        break;
    }
    case 82:
        if (((Obj1128 *)u->script)->subs->pc != 0)
            return 0;
        script->pc += 1;
        break;
    case 83:
        script->res2 = BattleUnit_IsGroup65Or74Or7E(u);
        script->pc += 1;
        break;
    case 84:
        BattleUnit_QueueNear(u, script->pc[1], F(2), script->pc[3]);
        script->pc += 4;
        break;
    case 85:
        BattleUnit_QueueFar(u, script->pc[1], F(2), script->pc[3]);
        script->pc += 4;
        break;
    case 86:
        BattleUnit_SetZoom(u, script->pc[1], F(2), script->pc[3], 0);
        script->pc += 4;
        break;
    case 87:
        BattleUnit_QueueZoom(u, script->pc[1], script->pc[2], F(3), script->pc[4], script->pc[5]);
        script->pc += 6;
        break;
    case 88:
        BattleUnit_SetShift(u, script->pc[1], script->pc[2], script->pc[3], 0);
        script->pc += 4;
        break;
    case 89:
        BattleUnit_QueueShift(u, script->pc[1], script->pc[2], script->pc[3], script->pc[4], script->pc[5]);
        script->pc += 6;
        break;
    case 90:
        BattleUnit_SetBloom(u, script->pc[1], script->pc[2], script->pc[3], script->pc[4], 0);
        script->pc += 5;
        break;
    case 91:
        BattleUnit_QueueBloom(
            u, script->pc[1], script->pc[2], script->pc[3], script->pc[4], script->pc[5], script->pc[6]);
        script->pc += 7;
        break;
    case 92:
        BattleUnit_QueueEffectAt(u, script->pc[1], script->pc[2], script->pc[3], script->pc[4], F(5), F(6), F(7));
        script->pc += 8;
        break;
    case 93:
        BattleUnit_StartEffectAt(u, script->pc[1], script->pc[2], 0, F(3), F(4), F(5));
        script->pc += 6;
        break;
    case 94: {
        int x = script->pc[2];
        int k = script->pc[1];
        int *str = script->pc + 3;
        int act = 0;
        if (k == 0)
            act = ((int)u->actor);
        else if (k == 1 && u->foe)
            act = ((int)u->foe->actor);
        else if (k == 2 && u->master)
            act = ((int)u->master->actor);
        if (act != 0)
            Actor_ShowShape((Actor *)act, (const char *)str, x);
        script->pc += 2;
        {
            int *q = script->pc;
            int n = strlen(script->str + 4) + 1;
            script->pc = q + ((n + 3) & ~3) / 4;
        }
        script->pc += 1;
        break;
    }
    case 95: {
        int k = script->pc[1];
        int x = script->pc[2];
        int y = script->pc[3];
        BattleUnit *t = 0;
        if (k == 0)
            t = u;
        else if (k == 1 && u->foe)
            t = u->foe;
        else if (k == 2 && u->master)
            t = u->master;
        if (t != 0)
            BattleUnit_PlayMotion(t, x, y);
        script->pc += 4;
        break;
    }
    case 96: {
        int k = script->pc[1];
        script->pc++;
        BattleUnit *t = 0;
        if (!k)
            t = u;
        else if (k == 1 && u->foe)
            t = u->foe;
        else if (k == 2 && u->master)
            t = u->master;
        int ok = 0;
        if (t && BattleUnit_IsMotionDone(u))
            ok = 1;
        if (!ok)
            return 0;
        script->pc++;
        break;
    }
    case 97: {
        int x = script->pc[1];
        int y = script->pc[2];
        void *g = g_Camera;
        float value = F(3);
        if (g)
            GameCamera_SetShotBlend((GameCamera *)g, x, value, y);
    }
        script->pc = script->pc + 4;
        break;
    case 98:
        if (g_Camera)
            GameCamera_ClearShotBlends(g_Camera);
        script->pc += 1;
        break;
    case 99: {
        int *p;
        int n;
        BattleUnit_QueueText(u, script->pc[1], script->pc + 2, script->pc[3], script->pc[4]);
        p = script->pc;
        n = strlen((const char *)(p + 2)) + 1;
        script->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + 4 * sizeof(int)));
        break;
    }
    case 150:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        {
            int pad[2];
            Rng r;
            script->res2 = r.next() % *a;
        }
        break;
    case 151:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_SetState(u, *a, *b);
        break;
    case 152:
        if (((int)u->actor) != 0) {
            char *anm;
            anm = 0;
            anm = 0;
            anm = (char *)Chara_GetSlot(((Actor *)((int)u->actor))->id);
            if (anm) {
                char b1[64];
                char b2[64];
                memset(b1, 0, 0x40);
                sprintf(b1, D_08A1ED28, anm);
                memset(b2, 0, 0x40);
                sprintf(b2, D_08A1ED3C, anm);
                BattleUnit_LoadPropPair(u, b1, b2);
            }
        }
        script->pc = 2 + script->pc;
        break;
    case 153:
        BattleUnit_DeleteProp(u);
        script->pc += 1;
        break;
    case 154: {
        int x = script->pc[1];
        int y = script->pc[2];
        void *g = ((void *)u->prop);
        if (g != 0)
            BattleProp_PlayMotion((BattleProp *)g, x, 0 == y);
    }
        script->pc = script->pc + 3;
        break;
    case 155: {
        void *g = ((void *)u->prop);
        int f = script->pc[1];
        if (g)
            BattleProp_SetMotionFlag((BattleProp *)g, f != 0);
    }
        script->pc = script->pc + 2;
        break;
    case 156: {
        int v = 0;
        if (((void *)u->prop) != 0)
            v = BattleProp_IsMotionDone((BattleProp *)u->prop);
        script->res2 = script->res = v != 0;
        script->pc += 1;
        break;
    }
    case 160: {
        int f = script->pc[1];
        void *g = ((void *)u->prop);
        if (g)
            BattleProp_SetVisible((BattleProp *)g, f != 0);
    }
        script->pc += 2;
        break;
    case 161:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueuePropShow(u, *a, *b != 0, *c, *d);
        break;
    case 162:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_ShowProp(u, *a != 0, *b, 0);
        break;
    }
    return script->pc;
}
