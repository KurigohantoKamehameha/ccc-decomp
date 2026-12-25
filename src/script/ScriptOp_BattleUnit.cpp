#include "game/battle.h"
#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_funcs.h"
#include "game/vec.h"
#include "game/script.h"
#include "game/script_state.h"
#include "game/actor_funcs.h"
#include "game/battle_prop_funcs.h"
#include "game/battle_funcs.h"
#include "game/rng.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/game_camera_funcs.h"
#include "game/script_op_funcs.h"
#include "game/libc_funcs.h"
#include "game/camera_globals.h"

#define F(k) (((float *)script->pc)[k])

inline BattleUnit *UnitAt(Battle *battle, int i)
{
    if (i < 0 || i > 3)
        return 0;
    BattleUnit **units = ((BattleUnit **)battle->units);
    units += i;
    return *units;
}

int *ScriptOp_BattleUnit(Script *script)
{
    int *a;
    int *b;
    int *c;
    int *d;
    int *e;
    int *f;
    int *g;
    int unitIndex = script->owner->vars ? *script->owner->vars : 0;
    BattleUnit *unit = 0;
    Battle *battle = Battle_Get();
    if (battle)
        unit = UnitAt(battle, unitIndex);
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0: {
        Vec3WA v;
        v.x = ((float *)script->pc)[1];
        v.y = ((float *)script->pc)[2];
        v.z = ((float *)script->pc)[3];
        unit->position = v;
        script->pc += 4;
        break;
    }
    case 1:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        BattleUnit_SetState((BattleUnitView *)unit, *a, 0);
        break;
    case 2:
        if (!BattleUnit_IsStateDone(unit))
            return 0;
        script->pc += 1;
        break;
    case 3:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_SetTurnTarget(unit, *a, (unsigned char)(*b != 0));
        break;
    case 4: {
        int *p = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = p;
        BattleUnit_StartTurn(unit, *a, *b != 0, *p);
        script->pc += 1;
        break;
    }
    case 5: {
        Vec3WA v;
        v.x = ((float *)script->pc)[1];
        v.y = ((float *)script->pc)[2];
        v.z = ((float *)script->pc)[3];
        unit->turnPoint = v;
        script->pc += 4;
        break;
    }
    case 6:
        if (BattleUnit_IsTurning(unit))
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
        BattleUnit_QueueHit(unit, x1, x2, x3, x4, x5, x6, x7, Script_Arg(script, script->pc[8]));
        script->pc += 9;
        break;
    }
    case 11:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        int actionFlag = *a;
        unit->actionFlags |= actionFlag;
        break;
    case 12:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        BattleUnit_StartFade(unit, 1, *a);
        break;
    case 13:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        BattleUnit_StartFade(unit, 0, *a);
        break;
    case 14:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        BattleUnit_StartFadeOnDeath(unit, 0, *a);
        break;
    case 30:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueShot(unit, *a, *b, *c, *d, 0);
        break;
    case 31:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_StartShot(unit, *a, *b, 0, 0);
        break;
    case 32:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueShow(unit, *a, 0 != *b, *c, *d);
        break;
    case 33:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        int visible = *a;
        BattleUnit_Show(unit, 0 != visible, *b, 0);
        break;
    case 34:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        BattleUnit_QueueFreeze(unit, *a, *b, *c);
        break;
    case 35:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        BattleUnit_StartFreeze(unit, *a, 0);
        break;
    case 36:
        BattleUnit_QueueShake(unit, script->pc[1], script->pc[2], script->pc[3], F(4), F(5), script->pc[6]);
        script->pc += 7;
        break;
    case 37:
        BattleUnit_StartShake(unit, script->pc[1], script->pc[2], F(3), F(4), script->pc[5]);
        script->pc += 6;
        break;
    case 38:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueSlow(unit, *a, *b, *c, *d);
        break;
    case 39:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_StartSlow(unit, *a, *b, 0);
        break;
    case 40:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        script->pc = Script_ReadOperand(script, script->pc, &e);
        script->pc = Script_ReadOperand(script, script->pc, &f);
        script->pc = Script_ReadOperand(script, script->pc, &g);
        BattleUnit_QueueEffect(unit, *a, *b, *c, *d, *e, *f, *g);
        break;
    case 41:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        script->pc = Script_ReadOperand(script, script->pc, &e);
        if (*e == 0)
            BattleUnit_StartEffect(unit, *a, *b, *c, *d, 0);
        else if (*e == 1 && unit->foe)
            BattleUnit_StartEffect(unit->foe, *a, *b, *c, *d, 0);
        else if (*e == 2 && unit->master)
            BattleUnit_StartEffect(unit->master, *a, *b, *c, *d, 0);
        break;
    case 170:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        if (*b == 0) {
            BattleUnit_DeleteEffectById(unit, *a);
        } else if (1 == *b && unit->foe)
            BattleUnit_DeleteEffectById(unit->foe, *a);
        else if (*b == 2 && unit->master)
            BattleUnit_DeleteEffectById(unit->master, *a);
        break;
    case 171:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueEffectDelete(unit, *a, *b, *c, *d);
        break;
    case 42: {
        int x1 = Script_Arg(script, script->pc[1]);
        int x2 = Script_Arg(script, script->pc[2]);
        int x3 = Script_Arg(script, script->pc[3]);
        int x4 = Script_Arg(script, script->pc[4]);
        int x5 = Script_Arg(script, script->pc[5]);
        int x6 = Script_Arg(script, script->pc[6]);
        int x7 = Script_Arg(script, script->pc[7]);
        BattleUnit_QueueSkillHit(unit, x1, x2, x3, x4, x5, x6, x7 != 0);
        script->pc += 8;
        break;
    }
    case 43:
        script->pc += 1;
        break;
    case 44:
        BattleUnit_QueueRoll(unit, script->pc[1], F(2), script->pc[3], script->pc[4]);
        script->pc += 5;
        break;
    case 45:
        BattleUnit_StartRoll(unit, F(1), script->pc[2], 0);
        script->pc += 3;
        break;
    case 46:
        BattleUnit_QueueFov(unit, script->pc[1], F(2), script->pc[3], script->pc[4]);
        script->pc += 5;
        break;
    case 47:
        BattleUnit_StartFov(unit, F(1), script->pc[2], 0);
        script->pc += 3;
        break;
    case 50:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Actor_SetHands(unit->actor, *a, *b, 0);
        break;
    case 51:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Actor_ShowWeapon(unit->actor, *a, *b);
        break;
    case 52:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Actor_SelectFace(unit->actor, *a);
        break;
    case 53:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Actor_SetBlinkMode(unit->actor, *a);
        break;
    case 54:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueHands(unit, *a, *b, *c, *d);
        break;
    case 55:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueWeapon(unit, *a, *b, *c, *d);
        break;
    case 56:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        BattleUnit_QueueFace(unit, *a, *b, *c);
        break;
    case 57:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        int ol88719 = *a;
        BattleUnit_QueueBlink(unit, ol88719, *b, *c);
        break;
    case 58:
        if (battle)
            script->res2 = Battle_GetChain(battle);
        script->pc += 1;
        break;
    case 59:
        if (battle != 0) {
            int v = 0;
            bool neg;
            if (unit->side < 2) {
                BattleSide *side = battle->side;
                v = side[unit->side].chainCount;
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
        BattleUnit_QueueShot(unit, *a, *b, *c, *d, 1);
        break;
    case 61:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_StartShot(unit, *a, *b, 0, 1);
        break;
    case 62: {
        int x1 = Script_Arg(script, script->pc[1]);
        int x2 = Script_Arg(script, script->pc[2]);
        int x3 = Script_Arg(script, script->pc[3]);
        int x4 = Script_Arg(script, script->pc[4]);
        int x5 = Script_Arg(script, script->pc[5]);
        BattleUnit_QueueDamageNumber(unit, x1, x2, x3, x4, x5);
        script->pc += 6;
        break;
    }
    case 63: {
        int x1 = Script_Arg(script, script->pc[1]);
        int x2 = Script_Arg(script, script->pc[2]);
        int x3 = Script_Arg(script, script->pc[3]);
        BattleUnit_ShowDamageNumber(unit, x1, x2, x3, 0);
        script->pc += 4;
        break;
    }
    case 64: {
        int x1 = Script_Arg(script, script->pc[1]);
        int x2 = Script_Arg(script, script->pc[2]);
        int x3 = Script_Arg(script, script->pc[3]);
        BattleUnit_QueueField(unit, x1, x2, x3);
        script->pc += 4;
        break;
    }
    case 65:
        BattleUnit_ChangeField(unit, Script_Arg(script, script->pc[1]), 0);
        script->pc += 2;
        break;
    case 66: {
        int x1 = Script_Arg(script, script->pc[1]);
        int x2 = Script_Arg(script, script->pc[2]);
        int x3 = Script_Arg(script, script->pc[3]);
        int x4 = Script_Arg(script, script->pc[4]);
        int x5 = Script_Arg(script, script->pc[5]);
        int x6 = Script_Arg(script, script->pc[6]);
        BattleUnit_QueueScreenFade(unit, x1, x2, x3, x4, x5, x6);
        script->pc += 7;
        break;
    }
    case 67: {
        int x1 = Script_Arg(script, script->pc[1]);
        int x2 = Script_Arg(script, script->pc[2]);
        int x3 = Script_Arg(script, script->pc[3]);
        int x4 = Script_Arg(script, script->pc[4]);
        BattleUnit_StartScreenFade(unit, x1, x2, x3, x4, 0);
        script->pc += 5;
        break;
    }
    case 68:
        BattleUnit_RequestHougu(unit);
        script->pc += 1;
        break;
    case 69:
        if (!BattleUnit_UpdateHouguLoad(unit))
            return 0;
        script->pc += 1;
        break;
    case 70:
        BattleUnit_ReleaseHougu(unit);
        script->pc += 1;
        break;
    case 71:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueHold(unit, *a, *b, *c, *d);
        break;
    case 72:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_Hold(unit, *a, *b, 0);
        break;
    case 73:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueFieldFade(unit, *a, *c, *b, *d);
        break;
    case 74:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_StartFieldFade(unit, *b, *a, 0);
        break;
    case 75:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueueFade(unit, *a, *c, *b, *d);
        break;
    case 76:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_FadeIf(unit, *a, *b, 0);
        break;
    case 77:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        BattleUnit_QueueActionVoice(unit, *a, *b, *c);
        break;
    case 78:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        BattleUnit_ActionVoiceIf(unit, *a, 0);
        break;
    case 79:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        BattleUnit_PlayVoice(unit, *a, 0);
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
        BattleUnit_QueueMove(unit, x1, x2, x3, x4, f0, f1, f2);
        script->pc += 8;
        break;
    }
    case 81: {
        int x1 = Script_Arg(script, script->pc[1]);
        int x2 = Script_Arg(script, script->pc[2]);
        BattleUnit_MoveTo((Unit *)unit, x1, x2, 0, F(3), F(4), F(5));
        script->pc += 6;
        break;
    }
    case 82:
        if (((Script *)unit->script)->subs->pc != 0)
            return 0;
        script->pc += 1;
        break;
    case 83:
        script->res2 = BattleUnit_IsGroup65Or74Or7E(unit);
        script->pc += 1;
        break;
    case 84:
        BattleUnit_QueueNear(unit, script->pc[1], F(2), script->pc[3]);
        script->pc += 4;
        break;
    case 85:
        BattleUnit_QueueFar(unit, script->pc[1], F(2), script->pc[3]);
        script->pc += 4;
        break;
    case 86:
        BattleUnit_SetZoom(unit, script->pc[1], F(2), script->pc[3], 0);
        script->pc += 4;
        break;
    case 87:
        BattleUnit_QueueZoom(unit, script->pc[1], script->pc[2], F(3), script->pc[4], script->pc[5]);
        script->pc += 6;
        break;
    case 88:
        BattleUnit_SetShift(unit, script->pc[1], script->pc[2], script->pc[3], 0);
        script->pc += 4;
        break;
    case 89:
        BattleUnit_QueueShift(unit, script->pc[1], script->pc[2], script->pc[3], script->pc[4], script->pc[5]);
        script->pc += 6;
        break;
    case 90:
        BattleUnit_SetBloom(unit, script->pc[1], script->pc[2], script->pc[3], script->pc[4], 0);
        script->pc += 5;
        break;
    case 91:
        BattleUnit_QueueBloom(
            unit, script->pc[1], script->pc[2], script->pc[3], script->pc[4], script->pc[5], script->pc[6]);
        script->pc += 7;
        break;
    case 92:
        BattleUnit_QueueEffectAt(unit, script->pc[1], script->pc[2], script->pc[3], script->pc[4], F(5), F(6), F(7));
        script->pc += 8;
        break;
    case 93:
        BattleUnit_StartEffectAt(unit, script->pc[1], script->pc[2], 0, F(3), F(4), F(5));
        script->pc += 6;
        break;
    case 94: {
        int x = script->pc[2];
        int k = script->pc[1];
        int *str = script->pc + 3;
        int act = 0;
        if (k == 0)
            act = ((int)unit->actor);
        else if (k == 1 && unit->foe)
            act = ((int)unit->foe->actor);
        else if (k == 2 && unit->master)
            act = ((int)unit->master->actor);
        if (act != 0)
            Actor_ShowShape((Actor *)act, (const char *)str, x);
        script->pc += 2;
        {
            int *q = script->pc;
            int len = strlen(script->str + 4) + 1;
            script->pc = q + STRING_WORDS(len);
        }
        script->pc += 1;
        break;
    }
    case 95: {
        int k = script->pc[1];
        int x = script->pc[2];
        int y = script->pc[3];
        BattleUnit *target = 0;
        if (k == 0)
            target = unit;
        else if (k == 1 && unit->foe)
            target = unit->foe;
        else if (k == 2 && unit->master)
            target = unit->master;
        if (target != 0)
            BattleUnit_PlayMotion(target, x, y);
        script->pc += 4;
        break;
    }
    case 96: {
        int k = script->pc[1];
        script->pc++;
        BattleUnit *target = 0;
        if (!k)
            target = unit;
        else if (k == 1 && unit->foe)
            target = unit->foe;
        else if (k == 2 && unit->master)
            target = unit->master;
        int ok = 0;
        if (target && BattleUnit_IsMotionDone(unit))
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
        int len;
        BattleUnit_QueueText(unit, script->pc[1], (char *)(script->pc + 2), script->pc[3], script->pc[4]);
        p = script->pc;
        len = strlen((const char *)(p + 2)) + 1;
        script->pc = AFTER_STRING(p, len, 4);
        break;
    }
    case 150:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        {
            int pad[2];
            Rng r;
            script->res2 = r.Next() % *a;
        }
        break;
    case 151:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_SetState((BattleUnitView *)unit, *a, *b);
        break;
    case 152:
        if (((int)unit->actor) != 0) {
            char *charaName;
            charaName = 0;
            charaName = 0;
            charaName = (char *)Chara_GetSlot(((Actor *)((int)unit->actor))->id);
            if (charaName) {
                char path1[64];
                char path2[64];
                memset(path1, 0, 0x40);
                sprintf(path1, "obj/%s/0001.psp.Im", charaName);
                memset(path2, 0, 0x40);
                sprintf(path2, "obj/%s/0001.mob", charaName);
                BattleUnit_LoadPropPair(unit, (int)path1, (int)path2);
            }
        }
        script->pc = 2 + script->pc;
        break;
    case 153:
        BattleUnit_DeleteProp(unit);
        script->pc += 1;
        break;
    case 154: {
        int x = script->pc[1];
        int y = script->pc[2];
        void *g = ((void *)unit->prop);
        if (g != 0)
            BattleProp_PlayMotion((BattleProp *)g, x, 0 == y);
    }
        script->pc = script->pc + 3;
        break;
    case 155: {
        void *g = ((void *)unit->prop);
        int f = script->pc[1];
        if (g)
            BattleProp_SetMotionFlag((BattleProp *)g, f != 0);
    }
        script->pc = script->pc + 2;
        break;
    case 156: {
        int v = 0;
        if (((void *)unit->prop) != 0)
            v = BattleProp_IsMotionDone((BattleProp *)unit->prop);
        script->res2 = script->res = v != 0;
        script->pc += 1;
        break;
    }
    case 160: {
        int f = script->pc[1];
        void *g = ((void *)unit->prop);
        if (g)
            BattleProp_SetVisible((BattleProp *)g, f != 0);
    }
        script->pc += 2;
        break;
    case 161:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        BattleUnit_QueuePropShow(unit, *a, *b != 0, *c, *d);
        break;
    case 162:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_ShowProp(unit, *a != 0, *b, 0);
        break;
    }
    return script->pc;
}
