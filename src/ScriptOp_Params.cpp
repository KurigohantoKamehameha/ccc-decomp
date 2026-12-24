#include "game/field_obj.h"
#include "game/vec_copy.h"
#include "game/vec.h"
#include "game/script.h"
#include "game/game_camera.h"
#include "game/actor_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/script_funcs.h"
#include "game/script_op_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/model_funcs.h"
#include "game/libc_funcs.h"
#include "game/camera_globals.h"

struct GameCameraView : GameCamera {
    void Set560(bool b) { camAnimPaused = b; }
};

struct Flags {
    unsigned int v;

    void Set(unsigned int m) { v |= m; }
};

struct Target {
    char p[0x84];
    int length;
};

struct __attribute__((aligned(16))) Mtx {
    char p[0x30];
    float x, y, z;
};

inline void Sub(Vec3Copy &o, const Vec3Copy &a, const Vec3Copy &b)
{
    Vec3Copy r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o = r;
}

inline void Normalize(Vec3Copy &o, const Vec3Copy &v)
{
    Vec3Copy r;
    Vfpu_Vec3Normalize(&r, &v);
    o = r;
}

extern "C" void GameCamera_SetFov(GameCameraView *c, float f);
extern "C" void GameCamera_Dolly(GameCameraView *c, Vec3Copy *v, float f);
extern "C" unsigned char GameCamera_IsMoveDone(GameCameraView *c);
extern "C" void GameCamera_ClearMove(GameCameraView *c);
extern "C" void GameCamera_SetMode(GameCameraView *c, int a, int b);
extern "C" int GameCamera_TestModel(GameCameraView *c, int a);
extern "C" void GameCamera_FaceTarget(GameCameraView *c);
extern "C" void GameCamera_StartShake(GameCameraView *c, int a, int b, float f, float g);
extern "C" int GameCamera_IsShaking(GameCameraView *c);
extern "C" void GameCamera_StartOrbit(GameCameraView *c, int a, float f, int b, float g, int d, float h);
extern "C" int GameCamera_IsOrbiting(GameCameraView *c);
extern "C" void GameCamera_SetRoll(GameCameraView *c, float f);
extern "C" void GameCamera_StartRollStep(GameCameraView *c, int a, float f);
extern "C" void GameCamera_StartFovStep(GameCameraView *c, int a, float f);
extern "C" void GameCamera_HaltShake(GameCameraView *c);
extern "C" void GameCamera_StartShakeEx(
    GameCameraView *c, int a, int b, float f, float g, float h, float i, float j, float k);
extern "C" void GameCamera_SetNear(GameCameraView *c, float f);
extern "C" void GameCamera_SetFar(GameCameraView *c, float f);
extern "C" void GameCamera_SetFovNow(GameCameraView *c, float f);
extern "C" void GameCamera_SetRollNow(GameCameraView *c, float f);
extern "C" void GameCamera_ApplyToCamera(GameCameraView *c);
extern "C" void GameCamera_BuildView(GameCameraView *c);
extern "C" void GameCamera_BuildProjection(GameCameraView *c);
extern "C" void GameCamera_ApplyView(GameCameraView *c);
extern "C" void GameCamera_ApplyProjection(GameCameraView *c);

inline bool Check()
{
    Target *tg = (*(Target **)&((GameCameraView *)g_Camera)->camAnim);
    if (tg)
        return (float)tg->length <= ((GameCameraView *)g_Camera)->camAnimTime;
    return true;
}

int *ScriptOp_Params(Script *s)
{
    Vec3WA t;
    Vec3WA *pt = &t;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        ((GameCameraView *)g_Camera)->eye = v;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 4;
        break;
    }
    case 1: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        ((GameCameraView *)g_Camera)->target = v;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 4;
        break;
    }
    case 2:
        GameCamera_SetFov(((GameCameraView *)g_Camera), ((float *)s->pc)[1] * 0.017453292f);
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 2;
        break;
    case 3: {
        float a = ((float *)s->pc)[1];
        Vec3Copy d;
        Vec3Copy n;
        Sub(d, *(Vec3Copy *)&((GameCameraView *)g_Camera)->target, *(Vec3Copy *)&((GameCameraView *)g_Camera)->eye);
        Normalize(n, d);
        GameCamera_Dolly(((GameCameraView *)g_Camera), &n, a);
        s->pc += 2;
        break;
    }
    case 5: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        (*(Vec3WA *)&((GameCameraView *)g_Camera)->moveFromEye) = v;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 4;
        break;
    }
    case 6: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        (*(Vec3WA *)&((GameCameraView *)g_Camera)->moveFromTarget) = v;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 4;
        break;
    }
    case 7: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        (*(Vec3WA *)&((GameCameraView *)g_Camera)->moveToEye) = v;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 4;
        break;
    }
    case 8: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        (*(Vec3WA *)&((GameCameraView *)g_Camera)->moveToTarget) = v;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 4;
        break;
    }
    case 9:
        ((GameCameraView *)g_Camera)->moveFrames = s->pc[1];
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 2;
        break;
    case 10: {
        int v;
        if (s->pc[1] == 0)
            v = 0;
        else if (s->pc[1] == 1)
            v = 1;
        else
            v = 2;
        ((GameCameraView *)g_Camera)->moveEase = v;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 2;
        break;
    }
    case 11:
        if (!GameCamera_IsMoveDone(((GameCameraView *)g_Camera)))
            return 0;
        s->pc += 1;
        break;
    case 12:
        GameCamera_ClearMove(((GameCameraView *)g_Camera));
        s->pc += 1;
        break;
    case 13: {
        int *a;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        GameCamera_SetMode(((GameCameraView *)g_Camera), *a, 0);
        break;
    }
    case 14: {
        int *a;
        int *b;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        ((GameCameraView *)g_Camera)->actorKind = *b;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        break;
    }
    case 15: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        (*(Vec3WA *)&((GameCameraView *)g_Camera)->eyeOffset) = v;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 4;
        break;
    }
    case 16:
        GameCamera_SetMode(((GameCameraView *)g_Camera), ((GameCameraView *)g_Camera)->prevMode, 0);
        s->pc += 1;
        break;
    case 17: {
        int *a;
        int r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = GameCamera_TestModel(((GameCameraView *)g_Camera), *a);
        s->res = r;
        s->res2 = r;
        break;
    }
    case 18:
        GameCamera_FaceTarget(((GameCameraView *)g_Camera));
        s->pc += 1;
        break;
    case 19: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        ((GameCameraView *)g_Camera)->pathEyeBase = v;
        s->pc += 4;
        break;
    }
    case 20: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        ((GameCameraView *)g_Camera)->pathTargetOffset = v;
        s->pc += 4;
        break;
    }
    case 21: {
        float x = ((float *)s->pc)[1];
        float y = ((float *)s->pc)[2];
        ((GameCameraView *)g_Camera)->yawMin = x;
        ((GameCameraView *)g_Camera)->yawMax = y;
    }
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 3;
        break;
    case 22:
        GameCamera_StartShake(((GameCameraView *)g_Camera), s->pc[1], s->pc[2], ((float *)s->pc)[3], ((float *)s->pc)[4]);
        s->pc += 5;
        break;
    case 23:
        if (GameCamera_IsShaking(((GameCameraView *)g_Camera)))
            return 0;
        s->pc += 1;
        break;
    case 24:
        t.x = ((GameCameraView *)g_Camera)->eye.x;
        t.y = ((GameCameraView *)g_Camera)->eye.y;
        t.z = ((GameCameraView *)g_Camera)->eye.z;
        (*(Vec3WA *)&((GameCameraView *)g_Camera)->moveFromEye) = t;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        t.x = ((GameCameraView *)g_Camera)->target.x;
        t.y = ((GameCameraView *)g_Camera)->target.y;
        t.z = ((GameCameraView *)g_Camera)->target.z;
        (*(Vec3WA *)&((GameCameraView *)g_Camera)->moveFromTarget) = t;
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 1;
        break;
    case 25: {
        int *a;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        ((GameCameraView *)g_Camera)->pathId = *a;
        break;
    }
    case 26:
        GameCamera_StartOrbit(
            ((GameCameraView *)g_Camera), s->pc[1], ((float *)s->pc)[2], s->pc[3], ((float *)s->pc)[4], s->pc[5], ((float *)s->pc)[6]);
        s->pc += 7;
        break;
    case 27: {
        int n1 = s->pc[1];
        float a = ((float *)s->pc)[2];
        int n2 = s->pc[3];
        float b = ((float *)s->pc)[4];
        int n3 = s->pc[5];
        float c = ((float *)s->pc)[6];
        float r1, r2;
        float r3 = 0.0f;
        if (n1 > 0)
            r1 = a / (float)n1;
        else
            r1 = 0.0f;
        if (n2 > 0)
            r2 = b / (float)n2;
        else
            r2 = 0.0f;
        if (n3 > 0)
            r3 = c / (float)n3;
        else
            r3 = 0.0f;
        GameCamera_StartOrbit(((GameCameraView *)g_Camera), n1, r1, n2, r2, n3, r3);
        s->pc += 7;
        break;
    }
    case 28:
        if (GameCamera_IsOrbiting(((GameCameraView *)g_Camera)))
            return 0;
        s->pc += 1;
        break;
    case 29:
        GameCamera_SetRoll(((GameCameraView *)g_Camera), ((float *)s->pc)[1]);
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        s->pc += 2;
        break;
    case 30: {
        float a = ((float *)s->pc)[1];
        GameCamera_StartRollStep(((GameCameraView *)g_Camera), s->pc[2], a);
    }
        s->pc += 3;
        break;
    case 31: {
        float a = ((float *)s->pc)[1];
        GameCamera_StartFovStep(((GameCameraView *)g_Camera), s->pc[2], a);
    }
        s->pc += 3;
        break;
    case 32: {
        int *a;
        int v;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        v = *a;
        if (v == 13 || v == 1) {
            ((GameCameraView *)g_Camera)->flags |= 0x10;
            ((GameCameraView *)g_Camera)->approachFrames = 5;
        }
        ((GameCameraView *)g_Camera)->prevMode = ((GameCameraView *)g_Camera)->mode;
        ((GameCameraView *)g_Camera)->mode = v;
        GameCamera_HaltShake(((GameCameraView *)g_Camera));
        break;
    }
    case 33:
        ((GameCameraView *)g_Camera)->Set560(s->pc[1] != 0);
        s->pc += 1;
        break;
    case 34: {
        if (!Check())
            return 0;
        s->pc += 1;
        break;
    }
    case 35: {
        int *a;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        ((GameCameraView *)g_Camera)->flags |= *a;
        break;
    }
    case 36:
        GameCamera_StartShakeEx(((GameCameraView *)g_Camera), 4, s->pc[1], ((float *)s->pc)[2], ((float *)s->pc)[3], ((float *)s->pc)[4],
            ((float *)s->pc)[5], ((float *)s->pc)[6], ((float *)s->pc)[7]);
        s->pc += 8;
        break;
    case 37: {
        Actor *act = Actor_FindByName((char *)(s->pc + 1));
        {
            int *p = s->pc;
            int n = strlen((const char *)(p + 1)) + 1;
            s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        }
        if (act) {
            Vec3WA v;
            Mtx m;
            float ang = Actor_GetYaw(act);
            Model_GetWorldMatrixById(&act->model, 2, &m);
            v.x = m.x + sinf(ang) * ((float *)s->pc)[0];
            v.y = m.y + ((float *)s->pc)[1];
            v.z = m.z + cosf(ang) * ((float *)s->pc)[0];
            ((GameCameraView *)g_Camera)->eye = v;
            ((GameCameraView *)g_Camera)->flags |= 0x20;
        }
        s->pc += 2;
        break;
    }
    case 38: {
        Actor *act = Actor_FindByName((char *)(s->pc + 1));
        {
            int *p = s->pc;
            int n = strlen((const char *)(p + 1)) + 1;
            s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        }
        if (act) {
            Vec3WA v;
            Mtx m;
            float ang = Actor_GetYaw(act);
            Model_GetWorldMatrixById(&act->model, 2, &m);
            v.x = m.x + sinf(ang) * ((float *)s->pc)[0];
            v.y = m.y + ((float *)s->pc)[1];
            v.z = m.z + cosf(ang) * ((float *)s->pc)[0];
            ((GameCameraView *)g_Camera)->target = v;
            ((GameCameraView *)g_Camera)->flags |= 0x20;
        }
        s->pc += 2;
        break;
    }
    case 39: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1] * 0.017453292f;
        v.y = ((float *)s->pc)[2] * 0.017453292f;
        v.z = ((float *)s->pc)[3] * 0.017453292f;
        ((GameCameraView *)g_Camera)->angles = v;
        s->pc += 4;
        break;
    }
    case 40: {
        int *a;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        ((GameCameraView *)g_Camera)->smoothFrame = *a;
        break;
    }
    case 41: {
        int *a;
        FieldObj *o;
        int *p;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        o = FieldObj_FindByName((const char *)(s->pc + 2), *a);
        if (o) {
            float ang = o->rotation.y;
            Vec3WA v;
            v.x = o->position.x + sinf(ang) * ((float *)s->pc)[0];
            v.y = o->position.y + ((float *)s->pc)[1];
            v.z = o->position.z + cosf(ang) * ((float *)s->pc)[0];
            (*(Vec3WA *)&((GameCameraView *)g_Camera)->moveToEye) = v;
            ((GameCameraView *)g_Camera)->flags |= 0x20;
        }
        p = s->pc;
        {
            int n = strlen((const char *)(p + 2)) + 1;
            s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + 2 * sizeof(int)));
        }
        break;
    }
    case 42: {
        int *a;
        FieldObj *o;
        int *p;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        o = FieldObj_FindByName((const char *)(s->pc + 2), *a);
        if (o) {
            float ang = o->rotation.y;
            Vec3WA v;
            v.x = o->position.x + sinf(ang) * ((float *)s->pc)[0];
            v.y = o->position.y + ((float *)s->pc)[1];
            v.z = o->position.z + cosf(ang) * ((float *)s->pc)[0];
            (*(Vec3WA *)&((GameCameraView *)g_Camera)->moveToTarget) = v;
            ((GameCameraView *)g_Camera)->flags |= 0x20;
        }
        p = s->pc;
        {
            int n = strlen((const char *)(p + 2)) + 1;
            s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + 2 * sizeof(int)));
        }
        break;
    }
    case 43:
        if (((GameCameraView *)g_Camera))
            GameCamera_HaltShake(((GameCameraView *)g_Camera));
        s->pc += 1;
        break;
    case 44: {
        float a = ((float *)s->pc)[1];
        if (((GameCameraView *)g_Camera))
            GameCamera_SetNear(((GameCameraView *)g_Camera), a);
    }
        s->pc += 2;
        break;
    case 45: {
        float a = ((float *)s->pc)[1];
        if (((GameCameraView *)g_Camera))
            GameCamera_SetFar(((GameCameraView *)g_Camera), a);
    }
        s->pc += 2;
        break;
    case 46:
        if (((GameCameraView *)g_Camera))
            GameCamera_SetNear(((GameCameraView *)g_Camera), 0.4f);
        s->pc += 1;
        break;
    case 47:
        if (((GameCameraView *)g_Camera))
            GameCamera_SetFar(((GameCameraView *)g_Camera), 10000.0f);
        s->pc += 1;
        break;
    case 48: {
        float x = ((float *)s->pc)[1];
        float y = ((float *)s->pc)[2];
        float z = ((float *)s->pc)[3];
        Actor *act = Actor_FindByName((const char *)(s->pc + 4));
        if (act) {
            Vec3WA v;
            v.x = ((float *)Actor_BackupPos(act))[0] + x;
            v.y = ((float *)Actor_BackupPos(act))[1] + y;
            v.z = ((float *)Actor_BackupPos(act))[2] + z;
            GameCamera_SetMode(((GameCameraView *)g_Camera), 5, 0);
            ((GameCameraView *)g_Camera)->eye = v;
        }
        {
            int *p = s->pc;
            int n;
            s->pc = p + 4;
            n = strlen(s->str) + 1;
            s->pc = p + 4 + ((n + 3) & ~3) / 4;
        }
        break;
    }
    case 49: {
        float x = ((float *)s->pc)[1];
        float y = ((float *)s->pc)[2];
        float z = ((float *)s->pc)[3];
        Actor *act = Actor_FindByName((const char *)(s->pc + 4));
        if (act) {
            Vec3WA v;
            v.x = ((float *)Actor_BackupPos(act))[0] + x;
            v.y = ((float *)Actor_BackupPos(act))[1] + y;
            v.z = ((float *)Actor_BackupPos(act))[2] + z;
            ((GameCameraView *)g_Camera)->target = v;
        }
        {
            int *p = s->pc;
            int n;
            s->pc = p + 4;
            n = strlen(s->str) + 1;
            s->pc = p + 4 + ((n + 3) & ~3) / 4;
        }
        break;
    }
    case 50:
        GameCamera_SetFovNow(((GameCameraView *)g_Camera), ((float *)s->pc)[1] * 0.017453292f);
        s->pc += 2;
        break;
    case 51:
        GameCamera_SetRollNow(((GameCameraView *)g_Camera), ((float *)s->pc)[1]);
        s->pc += 2;
        break;
    case 52: {
        Flags *fl;
        GameCamera_ApplyToCamera(((GameCameraView *)g_Camera));
        GameCamera_BuildView(((GameCameraView *)g_Camera));
        GameCamera_BuildProjection(((GameCameraView *)g_Camera));
        GameCamera_ApplyView(((GameCameraView *)g_Camera));
        GameCamera_ApplyProjection(((GameCameraView *)g_Camera));
        ((GameCameraView *)g_Camera)->flags |= 0x20;
        fl = ((Flags *)&((GameCameraView *)g_Camera)->camera);
        if (fl) {
            fl->Set(1);
            fl->Set(2);
        }
        s->pc += 1;
        break;
    }
    case 53:
        ((GameCameraView *)g_Camera)->flags |= 0x80;
        s->pc += 1;
        break;
    }
    return s->pc;
}
