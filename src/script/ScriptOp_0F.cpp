#include "game/vec.h"
#include "game/script.h"
#include "game/libc_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_funcs.h"
#include "game/script_funcs.h"
#include "game/script_op_funcs.h"

struct Obj {
    char p0[9];
    unsigned char pathDirty;
    char pA[0x80 - 0xA];
    void *motion;
    char p84[0x10C - 0x84];
    float frame;
    char p110[0x145 - 0x110];
    bool loop;
    char p146[0x1C0 - 0x146];
    unsigned char motionPaused, uvPaused, colorPaused, materialPaused;

    void SetF9(bool v) { pathDirty = v; }

    void SetF1C0(bool v) { motionPaused = v; }

    void SetF1C1(bool v) { uvPaused = v; }

    void SetF1C2(bool v) { colorPaused = v; }

    void SetF1C3(bool v) { materialPaused = v; }
};

#define SKIP_STR(p)                                                                                                    \
    do {                                                                                                               \
        int *p_ = (p);                                                                                                 \
        int n_ = strlen(s->str) + 1;                                                                                   \
        (p) = p_ + ((n_ + 3) & ~3) / 4;                                                                                \
    } while (0)

int *ScriptOp_0F(Script *s)
{
    int *a;
    int *b;
    Vec3A v1, v2, v3;
    Vec2A u1, u2, u3;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        break;
    case 1:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Model_Dtor((Model *)((Obj *)*a), 3);
        break;
    case 2:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Model_Update((Model *)((Obj *)*a));
        break;
    case 3:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Model_DrawLists((Model *)((Obj *)*a));
        break;
    case 4:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        ((Obj *)*a)->SetF9(*b != 0);
        break;
    case 5: {
        int o;
        int *name;
        int *p;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        o = *a;
        name = s->pc;
        SKIP_STR(s->pc);
        p = s->pc;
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
        s->pc += 12;
        break;
    }
    case 6: {
        int o;
        int *name;
        int *p;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        o = *a;
        name = s->pc;
        SKIP_STR(s->pc);
        p = s->pc;
        u1.x = ((float *)p)[2];
        u1.y = ((float *)p)[3];
        u2.x = ((float *)p)[4];
        u2.y = ((float *)p)[5];
        u3.x = ((float *)p)[6];
        u3.y = ((float *)p)[7];
        Model_StartUvTween(o, (int)name, p[0], p[1], (Vec2W *)&u1, (Vec2W *)&u2, (Vec2W *)&u3, ((float *)p)[8] * 0.017453292f,
            ((float *)p)[9] * 0.017453292f, ((float *)p)[10] * 0.017453292f);
        s->pc += 11;
        break;
    }
    case 7: {
        int o;
        int *name;
        int *p;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        o = *a;
        name = s->pc;
        SKIP_STR(s->pc);
        p = s->pc;
        Model_StartColorTween(o, (int)name, p[0], p[1], p[2], p[3], p[4]);
        s->pc += 5;
        break;
    }
    case 8:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        ((Obj *)*a)->SetF1C0(*b != 0);
        break;
    case 9:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        ((Obj *)*a)->SetF1C1(*b != 0);
        break;
    case 10:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        ((Obj *)*a)->SetF1C2(*b != 0);
        break;
    case 11:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        ((Obj *)*a)->SetF1C3(*b != 0);
        break;
    case 12:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        {
            Obj *o = (Obj *)*a;
            o->loop = *b != 0;
        }
        break;
    case 13:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        Model_ShowMesh((Model *)((Obj *)*a), (const char *)s->pc, *b != 0);
        SKIP_STR(s->pc);
        break;
    case 14: {
        Obj *o;
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        o = (Obj *)*a;
        v = *b;
        {
            float fv = (float)v;
            if (fv < Motion_GetLength((Motion *)o->motion))
                o->frame = fv;
            else
                o->frame = Motion_GetLength((Motion *)o->motion);
        }
        break;
    }
    case 15: {
        int *p;
        int n;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        p = s->pc;
        n = strlen((const char *)p) + 1;
        s->pc = p + ((n + 3) & ~3) / 4;
        break;
    }
    case 16: {
        int *p;
        int *q;
        int n;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        p = s->pc;
        Model_EnableMaterialTween((Model *)((Obj *)*a), (const char *)p);
        q = s->pc;
        n = strlen((const char *)p) + 1;
        s->pc = q + ((n + 3) & ~3) / 4;
        break;
    }
    }
    return s->pc;
}
