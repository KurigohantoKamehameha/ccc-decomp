#include "game/addr.h"
#include "game/vec.h"
#include "game/script.h"
#include "game/libc_funcs.h"
#include "game/model_funcs.h"
#include "game/model_ops.h"
#include "game/motion.h"
#include "game/motion_funcs.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/script_op_funcs.h"
#include "game/force_inline.h"

#define DEG_TO_RAD 0.017453292f

inline void SetF9(Model *model, bool on)
{
    model->f9 = on;
}

FORCE_INLINE void DeleteModel(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    Model_Dtor((Model *)AS_POINTER(*a), 3);
}

FORCE_INLINE void UpdateModel(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    Model_Update((Model *)AS_POINTER(*a));
}

FORCE_INLINE void DrawModel(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    Model_DrawLists((Model *)AS_POINTER(*a));
}

FORCE_INLINE void SetModelF9(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    SetF9((Model *)AS_POINTER(*a), *b != 0);
}

FORCE_INLINE void StartBoneTween(Script *script, int *&a, Vec3A &from, Vec3A &to, Vec3A &step)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    Addr model = *a;
    int *name = script->pc;
    SkipStringReread(script);
    int *p = script->pc;
    float *values = (float *)p;
    from.x = values[3];
    from.y = values[4];
    from.z = values[5];
    to.x = values[6];
    to.y = values[7];
    to.z = values[8];
    step.x = values[9];
    step.y = values[10];
    step.z = values[11];
    Model_StartBoneTween(
        (Model *)model, (const char *)name, p[0], p[1], p[2], (Vec3W *)&from, (Vec3W *)&to, (Vec3W *)&step);
    script->pc += 12;
}

FORCE_INLINE void StartUvTween(Script *script, int *&a, Vec2A &from, Vec2A &to, Vec2A &step)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    int model = *a;
    int *name = script->pc;
    SkipStringReread(script);
    int *p = script->pc;
    float *values = (float *)p;
    from.x = values[2];
    from.y = values[3];
    to.x = values[4];
    to.y = values[5];
    step.x = values[6];
    step.y = values[7];
    Model_StartUvTween(model, (Addr)name, p[0], p[1], (Vec2W *)&from, (Vec2W *)&to, (Vec2W *)&step,
        values[8] * DEG_TO_RAD, values[9] * DEG_TO_RAD, values[10] * DEG_TO_RAD);
    script->pc += 11;
}

FORCE_INLINE void StartColorTween(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    int model = *a;
    int *name = script->pc;
    SkipStringReread(script);
    int *p = script->pc;
    Model_StartColorTween(model, (Addr)name, p[0], p[1], p[2], p[3], p[4]);
    script->pc += 5;
}

FORCE_INLINE void PauseMotion(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    SetMotionPaused((Model *)AS_POINTER(*a), *b != 0);
}

FORCE_INLINE void PauseUv(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    SetUvPaused((Model *)AS_POINTER(*a), *b != 0);
}

FORCE_INLINE void PauseColor(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    SetColorPaused((Model *)AS_POINTER(*a), *b != 0);
}

FORCE_INLINE void PauseMaterial(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    SetMaterialPaused((Model *)AS_POINTER(*a), *b != 0);
}

FORCE_INLINE void SetModelLoop(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    Model *model = (Model *)AS_POINTER(*a);
    model->loop = *b != 0;
}

FORCE_INLINE void ShowMesh(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    Model_ShowMesh((Model *)AS_POINTER(*a), (const char *)script->pc, *b != 0);
    SkipStringReread(script);
}

FORCE_INLINE void SkipModelString(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    SkipString(script);
}

FORCE_INLINE void EnableMaterialTween(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    int *name = script->pc;
    Model_EnableMaterialTween((Model *)AS_POINTER(*a), (const char *)name);
    int *pc = script->pc;
    int size = strlen((const char *)name) + 1;
    script->pc = pc + STRING_WORDS(size);
}

int *ScriptOp_Model(Script *script)
{
    int *a;
    int *b;
    Vec3A from, to, step;
    Vec2A uvFrom, uvTo, uvStep;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        break;
    case 1:
        DeleteModel(script, a);
        break;
    case 2:
        UpdateModel(script, a);
        break;
    case 3:
        DrawModel(script, a);
        break;
    case 4:
        SetModelF9(script, a, b);
        break;
    case 5:
        StartBoneTween(script, a, from, to, step);
        break;
    case 6:
        StartUvTween(script, a, uvFrom, uvTo, uvStep);
        break;
    case 7:
        StartColorTween(script, a);
        break;
    case 8:
        PauseMotion(script, a, b);
        break;
    case 9:
        PauseUv(script, a, b);
        break;
    case 10:
        PauseColor(script, a, b);
        break;
    case 11:
        PauseMaterial(script, a, b);
        break;
    case 12:
        SetModelLoop(script, a, b);
        break;
    case 13:
        ShowMesh(script, a, b);
        break;
    case 14: {
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Model *model = (Model *)AS_POINTER(*a);
        float frame = (float)*b;
        if (frame < Motion_GetLength((Motion *)model->motion))
            model->frame = frame;
        else
            model->frame = Motion_GetLength((Motion *)model->motion);
        break;
    }
    case 15:
        SkipModelString(script, a);
        break;
    case 16:
        EnableMaterialTween(script, a);
        break;
    }
    return script->pc;
}
