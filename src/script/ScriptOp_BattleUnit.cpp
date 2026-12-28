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
#include "game/force_inline.h"

#define F(k) (((float *)script->pc)[k])

inline BattleUnit *UnitAt(Battle *battle, int i)
{
    if (i < 0 || i > 3)
        return 0;
    BattleUnit **units = ((BattleUnit **)battle->units);
    units += i;
    return *units;
}

FORCE_INLINE void ReadOperands3(Script *script, int *&a, int *&b, int *&c)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    script->pc = Script_ReadOperand(script, script->pc, &c);
}

FORCE_INLINE void ReadOperands4(Script *script, int *&a, int *&b, int *&c, int *&d)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    script->pc = Script_ReadOperand(script, script->pc, &c);
    script->pc = Script_ReadOperand(script, script->pc, &d);
}

// 0 is the unit itself, 1 its foe, 2 its master.
FORCE_INLINE BattleUnit *SelectUnit(BattleUnit *unit, int which)
{
    BattleUnit *target = 0;
    if (!which)
        target = unit;
    else if (which == 1 && unit->foe)
        target = unit->foe;
    else if (which == 2 && unit->master)
        target = unit->master;
    return target;
}

FORCE_INLINE void ReadVector(Script *script, Vec3WA &vector)
{
    vector.x = F(1);
    vector.y = F(2);
    vector.z = F(3);
}

FORCE_INLINE void SetUnitPosition(Script *script, BattleUnit *unit, Vec3WA &position)
{
    ReadVector(script, position);
    unit->position = position;
    script->pc += 4;
}

FORCE_INLINE void StartUnitTurn(Script *script, int *&target, int *&track, BattleUnit *unit)
{
    int *frames = Script_ReadOpOperands2(script, script->pc, &target, &track);
    script->pc = frames;
    BattleUnit_StartTurn(unit, *target, *track != 0, *frames);
    script->pc += 1;
}

FORCE_INLINE void SetTurnPoint(Script *script, BattleUnit *unit, Vec3WA &turnPoint)
{
    ReadVector(script, turnPoint);
    unit->turnPoint = turnPoint;
    script->pc += 4;
}

FORCE_INLINE void QueueHit(Script *script, BattleUnit *unit)
{
    int frame = Script_Arg(script, script->pc[1]);
    int sound = Script_Arg(script, script->pc[2]);
    int bone = Script_Arg(script, script->pc[3]);
    int effect = Script_Arg(script, script->pc[4]);
    int critSound = Script_Arg(script, script->pc[5]);
    int critBone = Script_Arg(script, script->pc[6]);
    int critEffect = Script_Arg(script, script->pc[7]);
    BattleUnit_QueueHit(
        unit, frame, sound, bone, effect, critSound, critBone, critEffect, Script_Arg(script, script->pc[8]));
    script->pc += 9;
}

FORCE_INLINE void StartEffect(
    Script *script, int *&id, int *&bone, int *&sound, int *&mode, int *&which, BattleUnit *unit)
{
    ReadOperands4(script, id, bone, sound, mode);
    script->pc = Script_ReadOperand(script, script->pc, &which);
    if (*which == 0)
        BattleUnit_StartEffect(unit, *id, *bone, *sound, *mode, 0);
    else if (*which == 1 && unit->foe)
        BattleUnit_StartEffect(unit->foe, *id, *bone, *sound, *mode, 0);
    else if (*which == 2 && unit->master)
        BattleUnit_StartEffect(unit->master, *id, *bone, *sound, *mode, 0);
}

FORCE_INLINE void QueueSkillHit(Script *script, BattleUnit *unit)
{
    int frame = Script_Arg(script, script->pc[1]);
    int sound = Script_Arg(script, script->pc[2]);
    int bone = Script_Arg(script, script->pc[3]);
    int effect = Script_Arg(script, script->pc[4]);
    int action = Script_Arg(script, script->pc[5]);
    int addsEffect = Script_Arg(script, script->pc[6]);
    int applies = Script_Arg(script, script->pc[7]);
    BattleUnit_QueueSkillHit(unit, frame, sound, bone, effect, action, addsEffect, applies != 0);
    script->pc += 8;
}

FORCE_INLINE void GetChainStep(Script *script, BattleUnit *unit, Battle *battle)
{
    if (battle) {
        int step = 0;
        if (unit->side < 2) {
            BattleSide *side = battle->side;
            step = side[unit->side].chainCount;
        }
        step = step - 1;
        bool beforeFirst = step < 0;
        if (beforeFirst)
            step = 0;
        script->res2 = step % 3;
    } else {
        script->res2 = 0;
    }
    script->pc += 1;
}

FORCE_INLINE void QueueDamageNumber(Script *script, BattleUnit *unit)
{
    int frame = Script_Arg(script, script->pc[1]);
    int kind = Script_Arg(script, script->pc[2]);
    int x = Script_Arg(script, script->pc[3]);
    int y = Script_Arg(script, script->pc[4]);
    int cond = Script_Arg(script, script->pc[5]);
    BattleUnit_QueueDamageNumber(unit, frame, kind, x, y, cond);
    script->pc += 6;
}

FORCE_INLINE void ShowDamageNumber(Script *script, BattleUnit *unit)
{
    int kind = Script_Arg(script, script->pc[1]);
    int x = Script_Arg(script, script->pc[2]);
    int y = Script_Arg(script, script->pc[3]);
    BattleUnit_ShowDamageNumber(unit, kind, x, y, 0);
    script->pc += 4;
}

FORCE_INLINE void QueueField(Script *script, BattleUnit *unit)
{
    int frame = Script_Arg(script, script->pc[1]);
    int field = Script_Arg(script, script->pc[2]);
    int cond = Script_Arg(script, script->pc[3]);
    BattleUnit_QueueField(unit, frame, field, cond);
    script->pc += 4;
}

FORCE_INLINE void QueueScreenFade(Script *script, BattleUnit *unit)
{
    int frame = Script_Arg(script, script->pc[1]);
    int from = Script_Arg(script, script->pc[2]);
    int to = Script_Arg(script, script->pc[3]);
    int length = Script_Arg(script, script->pc[4]);
    int mode = Script_Arg(script, script->pc[5]);
    int cond = Script_Arg(script, script->pc[6]);
    BattleUnit_QueueScreenFade(unit, frame, from, to, length, mode, cond);
    script->pc += 7;
}

FORCE_INLINE void StartScreenFade(Script *script, BattleUnit *unit)
{
    int from = Script_Arg(script, script->pc[1]);
    int to = Script_Arg(script, script->pc[2]);
    int length = Script_Arg(script, script->pc[3]);
    int mode = Script_Arg(script, script->pc[4]);
    BattleUnit_StartScreenFade(unit, from, to, length, mode, 0);
    script->pc += 5;
}

FORCE_INLINE void QueueMove(Script *script, BattleUnit *unit)
{
    int frame = Script_Arg(script, script->pc[1]);
    int mode = Script_Arg(script, script->pc[2]);
    int kind = Script_Arg(script, script->pc[3]);
    float x = F(4);
    float y = F(5);
    float z = F(6);
    int cond = Script_Arg(script, script->pc[7]);
    BattleUnit_QueueMove(unit, frame, mode, kind, cond, x, y, z);
    script->pc += 8;
}

FORCE_INLINE void MoveUnit(Script *script, BattleUnit *unit)
{
    int mode = Script_Arg(script, script->pc[1]);
    int kind = Script_Arg(script, script->pc[2]);
    BattleUnit_MoveTo((Unit *)unit, mode, kind, 0, F(3), F(4), F(5));
    script->pc += 6;
}

FORCE_INLINE void ShowShape(Script *script, BattleUnit *unit)
{
    int show = script->pc[2];
    int which = script->pc[1];
    int *name = script->pc + 3;
    Actor *actor = 0;
    if (!which)
        actor = unit->actor;
    else if (which == 1 && unit->foe)
        actor = unit->foe->actor;
    else if (which == 2 && unit->master)
        actor = unit->master->actor;
    if (actor)
        Actor_ShowShape(actor, (const char *)name, show);
    script->pc += 2;
    int *text = script->pc;
    int size = strlen(script->str + 4) + 1;
    script->pc = text + STRING_WORDS(size);
    script->pc += 1;
}

FORCE_INLINE void PlayMotion(Script *script, BattleUnit *unit)
{
    int which = script->pc[1];
    int motion = script->pc[2];
    int loopMode = script->pc[3];
    BattleUnit *target = SelectUnit(unit, which);
    if (target)
        BattleUnit_PlayMotion(target, motion, loopMode);
    script->pc += 4;
}

FORCE_INLINE void SetShotBlend(Script *script)
{
    int index = script->pc[1];
    int shot = script->pc[2];
    GameCamera *camera = (GameCamera *)g_Camera;
    float rate = F(3);
    if (camera)
        GameCamera_SetShotBlend(camera, index, rate, shot);
    script->pc += 4;
}

FORCE_INLINE void QueueText(Script *script, BattleUnit *unit)
{
    BattleUnit_QueueText(unit, script->pc[1], (char *)(script->pc + 2), script->pc[3], script->pc[4]);
    int *pc = script->pc;
    int len = strlen((const char *)(pc + 2)) + 1;
    script->pc = AFTER_STRING(pc, len, 4);
}

FORCE_INLINE void LoadPropPair(Script *script, BattleUnit *unit)
{
    if (unit->actor) {
        char *charaName = (char *)Chara_GetSlot(unit->actor->id);
        if (charaName) {
            char modelPath[64];
            char motionPath[64];
            memset(modelPath, 0, sizeof(modelPath));
            sprintf(modelPath, "obj/%s/0001.psp.Im", charaName);
            memset(motionPath, 0, sizeof(motionPath));
            sprintf(motionPath, "obj/%s/0001.mob", charaName);
            BattleUnit_LoadPropPair(unit, (int)modelPath, (int)motionPath);
        }
    }
    script->pc += 2;
}

FORCE_INLINE void PlayPropMotion(Script *script, BattleUnit *unit)
{
    int motion = script->pc[1];
    int once = script->pc[2];
    BattleProp *prop = (BattleProp *)unit->prop;
    if (prop)
        BattleProp_PlayMotion(prop, motion, once == 0);
    script->pc += 3;
}

FORCE_INLINE void SetPropMotionFlag(Script *script, BattleUnit *unit)
{
    BattleProp *prop = (BattleProp *)unit->prop;
    int paused = script->pc[1];
    if (prop)
        BattleProp_SetMotionFlag(prop, paused != 0);
    script->pc += 2;
}

FORCE_INLINE void IsPropMotionDone(Script *script, BattleUnit *unit)
{
    int done = 0;
    if (unit->prop)
        done = BattleProp_IsMotionDone((BattleProp *)unit->prop);
    script->res2 = script->res = done != 0;
    script->pc += 1;
}

FORCE_INLINE void SetPropVisible(Script *script, BattleUnit *unit)
{
    int visible = script->pc[1];
    BattleProp *prop = (BattleProp *)unit->prop;
    if (prop)
        BattleProp_SetVisible(prop, visible != 0);
    script->pc += 2;
}

FORCE_INLINE void DeleteEffect(Script *script, int *&id, int *&which, BattleUnit *unit)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &id, &which);
    if (*which == 0)
        BattleUnit_DeleteEffectById(unit, *id);
    else if (*which == 1 && unit->foe)
        BattleUnit_DeleteEffectById(unit->foe, *id);
    else if (*which == 2 && unit->master)
        BattleUnit_DeleteEffectById(unit->master, *id);
}

// Vectors stay in the case: as locals of the helpers they change the stack order.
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
        Vec3WA position;
        SetUnitPosition(script, unit, position);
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
    case 4:
        StartUnitTurn(script, a, b, unit);
        break;
    case 5: {
        Vec3WA turnPoint;
        SetTurnPoint(script, unit, turnPoint);
        break;
    }
    case 6:
        if (BattleUnit_IsTurning(unit))
            return 0;
        script->pc += 1;
        break;
    case 10:
        QueueHit(script, unit);
        break;
    case 11: {
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        int actionFlag = *a;
        unit->actionFlags |= actionFlag;
        break;
    }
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
        ReadOperands4(script, a, b, c, d);
        BattleUnit_QueueShot(unit, *a, *b, *c, *d, 0);
        break;
    case 31:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_StartShot(unit, *a, *b, 0, 0);
        break;
    case 32:
        ReadOperands4(script, a, b, c, d);
        BattleUnit_QueueShow(unit, *a, *b != 0, *c, *d);
        break;
    case 33:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_Show(unit, *a != 0, *b, 0);
        break;
    case 34:
        ReadOperands3(script, a, b, c);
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
        ReadOperands4(script, a, b, c, d);
        BattleUnit_QueueSlow(unit, *a, *b, *c, *d);
        break;
    case 39:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_StartSlow(unit, *a, *b, 0);
        break;
    case 40:
        ReadOperands4(script, a, b, c, d);
        script->pc = Script_ReadOperand(script, script->pc, &e);
        script->pc = Script_ReadOperand(script, script->pc, &f);
        script->pc = Script_ReadOperand(script, script->pc, &g);
        BattleUnit_QueueEffect(unit, *a, *b, *c, *d, *e, *f, *g);
        break;
    case 41:
        StartEffect(script, a, b, c, d, e, unit);
        break;
    case 170:
        DeleteEffect(script, a, b, unit);
        break;
    case 171:
        ReadOperands4(script, a, b, c, d);
        BattleUnit_QueueEffectDelete(unit, *a, *b, *c, *d);
        break;
    case 42:
        QueueSkillHit(script, unit);
        break;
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
        ReadOperands4(script, a, b, c, d);
        BattleUnit_QueueHands(unit, *a, *b, *c, *d);
        break;
    case 55:
        ReadOperands4(script, a, b, c, d);
        BattleUnit_QueueWeapon(unit, *a, *b, *c, *d);
        break;
    case 56:
        ReadOperands3(script, a, b, c);
        BattleUnit_QueueFace(unit, *a, *b, *c);
        break;
    case 57:
        ReadOperands3(script, a, b, c);
        BattleUnit_QueueBlink(unit, *a, *b, *c);
        break;
    case 58:
        if (battle)
            script->res2 = Battle_GetChain(battle);
        script->pc += 1;
        break;
    case 59:
        GetChainStep(script, unit, battle);
        break;
    case 60:
        ReadOperands4(script, a, b, c, d);
        BattleUnit_QueueShot(unit, *a, *b, *c, *d, 1);
        break;
    case 61:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_StartShot(unit, *a, *b, 0, 1);
        break;
    case 62:
        QueueDamageNumber(script, unit);
        break;
    case 63:
        ShowDamageNumber(script, unit);
        break;
    case 64:
        QueueField(script, unit);
        break;
    case 65:
        BattleUnit_ChangeField(unit, Script_Arg(script, script->pc[1]), 0);
        script->pc += 2;
        break;
    case 66:
        QueueScreenFade(script, unit);
        break;
    case 67:
        StartScreenFade(script, unit);
        break;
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
        ReadOperands4(script, a, b, c, d);
        BattleUnit_QueueHold(unit, *a, *b, *c, *d);
        break;
    case 72:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_Hold(unit, *a, *b, 0);
        break;
    case 73:
        ReadOperands4(script, a, b, c, d);
        BattleUnit_QueueFieldFade(unit, *a, *c, *b, *d);
        break;
    case 74:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_StartFieldFade(unit, *b, *a, 0);
        break;
    case 75:
        ReadOperands4(script, a, b, c, d);
        BattleUnit_QueueFade(unit, *a, *c, *b, *d);
        break;
    case 76:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_FadeIf(unit, *a, *b, 0);
        break;
    case 77:
        ReadOperands3(script, a, b, c);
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
    case 80:
        QueueMove(script, unit);
        break;
    case 81:
        MoveUnit(script, unit);
        break;
    case 82:
        if (((Script *)unit->script)->subs->pc)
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
    case 94:
        ShowShape(script, unit);
        break;
    case 95:
        PlayMotion(script, unit);
        break;
    case 96: {
        int which = script->pc[1];
        script->pc++;
        BattleUnit *target = SelectUnit(unit, which);
        int done = 0;
        // Original bug: asks unit instead of target.
        if (target && BattleUnit_IsMotionDone(unit))
            done = 1;
        if (!done)
            return 0;
        script->pc++;
        break;
    }
    case 97:
        SetShotBlend(script);
        break;
    case 98:
        if (g_Camera)
            GameCamera_ClearShotBlends(g_Camera);
        script->pc += 1;
        break;
    case 99:
        QueueText(script, unit);
        break;
    case 150: {
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        int pad[2];
        Rng r;
        script->res2 = r.Next() % *a;
        break;
    }
    case 151:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_SetState((BattleUnitView *)unit, *a, *b);
        break;
    case 152:
        LoadPropPair(script, unit);
        break;
    case 153:
        BattleUnit_DeleteProp(unit);
        script->pc += 1;
        break;
    case 154:
        PlayPropMotion(script, unit);
        break;
    case 155:
        SetPropMotionFlag(script, unit);
        break;
    case 156:
        IsPropMotionDone(script, unit);
        break;
    case 160:
        SetPropVisible(script, unit);
        break;
    case 161:
        ReadOperands4(script, a, b, c, d);
        BattleUnit_QueuePropShow(unit, *a, *b != 0, *c, *d);
        break;
    case 162:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        BattleUnit_ShowProp(unit, *a != 0, *b, 0);
        break;
    }
    return script->pc;
}
