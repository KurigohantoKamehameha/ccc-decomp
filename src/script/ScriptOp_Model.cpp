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

inline void SetF9(Model *model, bool on)
{
    model->f9 = on;
}

int *ScriptOp_Model(Script *script)
{
    int *a;
    int *b;
    Vec3A v1, v2, v3;
    Vec2A u1, u2, u3;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        break;
    case 1:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Model_Dtor((Model *)*a, 3);
        break;
    case 2:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Model_Update((Model *)*a);
        break;
    case 3:
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        Model_DrawLists((Model *)*a);
        break;
    case 4:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        SetF9((Model *)*a, *b != 0);
        break;
    case 5: {
        int o;
        int *name;
        int *p;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        o = *a;
        name = script->pc;
        SkipStringReread(script);
        p = script->pc;
        v1.x = ((float *)p)[3];
        v1.y = ((float *)p)[4];
        v1.z = ((float *)p)[5];
        v2.x = ((float *)p)[6];
        v2.y = ((float *)p)[7];
        v2.z = ((float *)p)[8];
        v3.x = ((float *)p)[9];
        v3.y = ((float *)p)[10];
        v3.z = ((float *)p)[11];
        Model_StartBoneTween((Model *)o, (int)name, p[0], p[1], p[2], (Vec3W *)&v1, (Vec3W *)&v2, (Vec3W *)&v3);
        script->pc += 12;
        break;
    }
    case 6: {
        int o;
        int *name;
        int *p;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        o = *a;
        name = script->pc;
        SkipStringReread(script);
        p = script->pc;
        u1.x = ((float *)p)[2];
        u1.y = ((float *)p)[3];
        u2.x = ((float *)p)[4];
        u2.y = ((float *)p)[5];
        u3.x = ((float *)p)[6];
        u3.y = ((float *)p)[7];
        Model_StartUvTween(o, (int)name, p[0], p[1], (Vec2W *)&u1, (Vec2W *)&u2, (Vec2W *)&u3,
            ((float *)p)[8] * 0.017453292f, ((float *)p)[9] * 0.017453292f, ((float *)p)[10] * 0.017453292f);
        script->pc += 11;
        break;
    }
    case 7: {
        int o;
        int *name;
        int *p;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        o = *a;
        name = script->pc;
        SkipStringReread(script);
        p = script->pc;
        Model_StartColorTween(o, (int)name, p[0], p[1], p[2], p[3], p[4]);
        script->pc += 5;
        break;
    }
    case 8:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        SetMotionPaused((Model *)*a, *b != 0);
        break;
    case 9:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        SetUvPaused((Model *)*a, *b != 0);
        break;
    case 10:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        SetColorPaused((Model *)*a, *b != 0);
        break;
    case 11:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        SetMaterialPaused((Model *)*a, *b != 0);
        break;
    case 12:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        {
            Model *model = (Model *)*a;
            model->loop = *b != 0;
        }
        break;
    case 13:
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        Model_ShowMesh((Model *)*a, (const char *)script->pc, *b != 0);
        SkipStringReread(script);
        break;
    case 14: {
        Model *model;
        int v;
        script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
        model = (Model *)*a;
        v = *b;
        {
            float frame = (float)v;
            if (frame < Motion_GetLength((Motion *)model->motion))
                model->frame = frame;
            else
                model->frame = Motion_GetLength((Motion *)model->motion);
        }
        break;
    }
    case 15: {
        int *p;
        int len;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        p = script->pc;
        len = strlen((const char *)p) + 1;
        script->pc = p + STRING_WORDS(len);
        break;
    }
    case 16: {
        int *p;
        int *q;
        int len;
        script->pc = Script_ReadOpOperand(script, script->pc, &a);
        p = script->pc;
        Model_EnableMaterialTween((Model *)*a, (const char *)p);
        q = script->pc;
        len = strlen((const char *)p) + 1;
        script->pc = q + STRING_WORDS(len);
        break;
    }
    }
    return script->pc;
}
