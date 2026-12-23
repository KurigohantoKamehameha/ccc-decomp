#include "game/vec_copy.h"
#include "game/vec.h"
#include "game/script.h"
struct Flags { unsigned int v; void Set(unsigned int m) { v |= m; } };
struct Target { char p[0x84]; int f84; };
struct Cam {
    char p0[0x48];
    unsigned int f48;
    char p4C[4];
    Flags f50;
    char p54[0x320 - 0x54];
    int f320;
    int f324;
    char p328[8];
    Vec3WA f330;
    Vec3WA f340;
    char p350[0x10];
    Vec3WA f360;
    Vec3WA f370;
    Vec3WA f380;
    char p390[0x3A8 - 0x390];
    float f3A8;
    float f3AC;
    char p3B0[8];
    int f3B8;
    int f3BC;
    Vec3WA f3C0;
    int f3D0;
    int f3D4;
    char p3D8[0x490 - 0x3D8];
    Vec3WA f490;
    Vec3WA f4A0;
    Vec3WA f4B0;
    Vec3WA f4C0;
    char p4D0[4];
    int f4D4;
    int f4D8;
    char p4DC[0x558 - 0x4DC];
    float f558;
    Target *f55C;
    unsigned char f560;
    void Set560(bool b) { f560 = b; }
};
struct __attribute__((aligned(16))) Mtx { char p[0x30]; float x, y, z; };
struct Obj { char p[0x170]; float x, y, z; char p17C[0x194 - 0x17C]; float ang; };
extern "C" Cam *g_Camera;
extern "C" unsigned int strlen(const char *s);
extern "C" void Vfpu_Vec3Sub(Vec3Copy *, const Vec3Copy *, const Vec3Copy *);
extern "C" void Vfpu_Vec3Normalize(Vec3Copy *, const Vec3Copy *);
inline void Sub(Vec3Copy &o, const Vec3Copy &a, const Vec3Copy &b) { Vec3Copy r; Vfpu_Vec3Sub(&r, &a, &b); o = r; }
inline void Normalize(Vec3Copy &o, const Vec3Copy &v) { Vec3Copy r; Vfpu_Vec3Normalize(&r, &v); o = r; }
extern "C" void GameCamera_SetFov(Cam *c, float f);
extern "C" void GameCamera_Dolly(Cam *c, Vec3Copy *v, float f);
extern "C" unsigned char GameCamera_IsMoveDone(Cam *c);
extern "C" void GameCamera_ClearMove(Cam *c);
extern "C" void GameCamera_SetMode(Cam *c, int a, int b);
extern "C" int GameCamera_TestModel(Cam *c, int a);
extern "C" void GameCamera_FaceTarget(Cam *c);
extern "C" void GameCamera_StartShake(Cam *c, int a, int b, float f, float g);
extern "C" int GameCamera_IsShaking(Cam *c);
extern "C" void GameCamera_StartOrbit(Cam *c, int a, float f, int b, float g, int d, float h);
extern "C" int GameCamera_IsOrbiting(Cam *c);
extern "C" void GameCamera_SetRoll(Cam *c, float f);
extern "C" void GameCamera_StartRollStep(Cam *c, int a, float f);
extern "C" void GameCamera_StartFovStep(Cam *c, int a, float f);
extern "C" void GameCamera_HaltShake(Cam *c);
extern "C" void GameCamera_StartShakeEx(Cam *c, int a, int b, float f, float g, float h, float i, float j, float k);
extern "C" void *Actor_FindByName(int *name);
extern "C" float Actor_GetYaw(void *a);
extern "C" void Model_GetWorldMatrixById(void *a, int b, Mtx *m);
extern "C" float func_08988F74(float f);
extern "C" float func_08988E4C(float f);
extern "C" Obj *FieldObj_FindByName(int *name, int a);
extern "C" void GameCamera_SetNear(Cam *c, float f);
extern "C" void GameCamera_SetFar(Cam *c, float f);
extern "C" float *Actor_BackupPos(void *a);
extern "C" void GameCamera_SetFovNow(Cam *c, float f);
extern "C" void GameCamera_SetRollNow(Cam *c, float f);
extern "C" void GameCamera_ApplyToCamera(Cam *c);
extern "C" void GameCamera_BuildView(Cam *c);
extern "C" void GameCamera_BuildProjection(Cam *c);
extern "C" void GameCamera_ApplyView(Cam *c);
extern "C" void GameCamera_ApplyProjection(Cam *c);
inline bool Check() { Target *tg = g_Camera->f55C; if (tg) return (float)tg->f84 <= g_Camera->f558; return true; }
extern "C" int *ScriptOp_Params(Script *s)
{
    Vec3WA t;
    Vec3WA *pt = &t;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        g_Camera->f340 = v;
        g_Camera->f48 |= 0x20;
        s->pc += 4;
        break;
    }
    case 1: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        g_Camera->f330 = v;
        g_Camera->f48 |= 0x20;
        s->pc += 4;
        break;
    }
    case 2:
        GameCamera_SetFov(g_Camera, ((float *)s->pc)[1] * 0.017453292f);
        g_Camera->f48 |= 0x20;
        s->pc += 2;
        break;
    case 3: {
        float a = ((float *)s->pc)[1];
        Vec3Copy d;
        Vec3Copy n;
        Sub(d, *(Vec3Copy *)&g_Camera->f330, *(Vec3Copy *)&g_Camera->f340);
        Normalize(n, d);
        GameCamera_Dolly(g_Camera, &n, a);
        s->pc += 2;
        break;
    }
    case 5: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        g_Camera->f490 = v;
        g_Camera->f48 |= 0x20;
        s->pc += 4;
        break;
    }
    case 6: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        g_Camera->f4A0 = v;
        g_Camera->f48 |= 0x20;
        s->pc += 4;
        break;
    }
    case 7: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        g_Camera->f4B0 = v;
        g_Camera->f48 |= 0x20;
        s->pc += 4;
        break;
    }
    case 8: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        g_Camera->f4C0 = v;
        g_Camera->f48 |= 0x20;
        s->pc += 4;
        break;
    }
    case 9:
        g_Camera->f4D4 = s->pc[1];
        g_Camera->f48 |= 0x20;
        s->pc += 2;
        break;
    case 10: {
        int v;
        if (s->pc[1] == 0) v = 0;
        else if (s->pc[1] == 1) v = 1;
        else v = 2;
        g_Camera->f4D8 = v;
        g_Camera->f48 |= 0x20;
        s->pc += 2;
        break;
    }
    case 11:
        if (!GameCamera_IsMoveDone(g_Camera)) return 0;
        s->pc += 1;
        break;
    case 12:
        GameCamera_ClearMove(g_Camera);
        s->pc += 1;
        break;
    case 13: {
        int *a;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        GameCamera_SetMode(g_Camera, *a, 0);
        break;
    }
    case 14: {
        int *a;
        int *b;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        g_Camera->f3BC = *b;
        g_Camera->f48 |= 0x20;
        break;
    }
    case 15: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        g_Camera->f3C0 = v;
        g_Camera->f48 |= 0x20;
        s->pc += 4;
        break;
    }
    case 16:
        GameCamera_SetMode(g_Camera, g_Camera->f324, 0);
        s->pc += 1;
        break;
    case 17: {
        int *a;
        int r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = GameCamera_TestModel(g_Camera, *a);
        s->res = r;
        s->res2 = r;
        break;
    }
    case 18:
        GameCamera_FaceTarget(g_Camera);
        s->pc += 1;
        break;
    case 19: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        g_Camera->f370 = v;
        s->pc += 4;
        break;
    }
    case 20: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        g_Camera->f360 = v;
        s->pc += 4;
        break;
    }
    case 21:
        {
            float x = ((float *)s->pc)[1];
            float y = ((float *)s->pc)[2];
            g_Camera->f3A8 = x;
            g_Camera->f3AC = y;
        }
        g_Camera->f48 |= 0x20;
        s->pc += 3;
        break;
    case 22:
        GameCamera_StartShake(g_Camera, s->pc[1], s->pc[2], ((float *)s->pc)[3], ((float *)s->pc)[4]);
        s->pc += 5;
        break;
    case 23:
        if (GameCamera_IsShaking(g_Camera)) return 0;
        s->pc += 1;
        break;
    case 24:
        t.x = g_Camera->f340.x;
        t.y = g_Camera->f340.y;
        t.z = g_Camera->f340.z;
        g_Camera->f490 = t;
        g_Camera->f48 |= 0x20;
        t.x = g_Camera->f330.x;
        t.y = g_Camera->f330.y;
        t.z = g_Camera->f330.z;
        g_Camera->f4A0 = t;
        g_Camera->f48 |= 0x20;
        s->pc += 1;
        break;
    case 25: {
        int *a;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        g_Camera->f3D0 = *a;
        break;
    }
    case 26:
        GameCamera_StartOrbit(g_Camera, s->pc[1], ((float *)s->pc)[2], s->pc[3], ((float *)s->pc)[4], s->pc[5], ((float *)s->pc)[6]);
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
        if (n1 > 0) r1 = a / (float)n1;
        else r1 = 0.0f;
        if (n2 > 0) r2 = b / (float)n2;
        else r2 = 0.0f;
        if (n3 > 0) r3 = c / (float)n3;
        else r3 = 0.0f;
        GameCamera_StartOrbit(g_Camera, n1, r1, n2, r2, n3, r3);
        s->pc += 7;
        break;
    }
    case 28:
        if (GameCamera_IsOrbiting(g_Camera)) return 0;
        s->pc += 1;
        break;
    case 29:
        GameCamera_SetRoll(g_Camera, ((float *)s->pc)[1]);
        g_Camera->f48 |= 0x20;
        s->pc += 2;
        break;
    case 30:
        {
            float a = ((float *)s->pc)[1];
            GameCamera_StartRollStep(g_Camera, s->pc[2], a);
        }
        s->pc += 3;
        break;
    case 31:
        {
            float a = ((float *)s->pc)[1];
            GameCamera_StartFovStep(g_Camera, s->pc[2], a);
        }
        s->pc += 3;
        break;
    case 32: {
        int *a;
        int v;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        v = *a;
        if (v == 13 || v == 1) {
            g_Camera->f48 |= 0x10;
            g_Camera->f3D4 = 5;
        }
        g_Camera->f324 = g_Camera->f320;
        g_Camera->f320 = v;
        GameCamera_HaltShake(g_Camera);
        break;
    }
    case 33:
        g_Camera->Set560(s->pc[1] != 0);
        s->pc += 1;
        break;
    case 34: {
        if (!Check()) return 0;
        s->pc += 1;
        break;
    }
    case 35: {
        int *a;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        g_Camera->f48 |= *a;
        break;
    }
    case 36:
        GameCamera_StartShakeEx(g_Camera, 4, s->pc[1], ((float *)s->pc)[2], ((float *)s->pc)[3], ((float *)s->pc)[4], ((float *)s->pc)[5], ((float *)s->pc)[6], ((float *)s->pc)[7]);
        s->pc += 8;
        break;
    case 37: {
        void *act = Actor_FindByName(s->pc + 1);
        {
            int *p = s->pc;
            int n = strlen((const char *)(p + 1)) + 1;
            s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        }
        if (act) {
            Vec3WA v;
            Mtx m;
            float ang = Actor_GetYaw(act);
            Model_GetWorldMatrixById((char *)act + 0x3F0, 2, &m);
            v.x = m.x + func_08988F74(ang) * ((float *)s->pc)[0];
            v.y = m.y + ((float *)s->pc)[1];
            v.z = m.z + func_08988E4C(ang) * ((float *)s->pc)[0];
            g_Camera->f340 = v;
            g_Camera->f48 |= 0x20;
        }
        s->pc += 2;
        break;
    }
    case 38: {
        void *act = Actor_FindByName(s->pc + 1);
        {
            int *p = s->pc;
            int n = strlen((const char *)(p + 1)) + 1;
            s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        }
        if (act) {
            Vec3WA v;
            Mtx m;
            float ang = Actor_GetYaw(act);
            Model_GetWorldMatrixById((char *)act + 0x3F0, 2, &m);
            v.x = m.x + func_08988F74(ang) * ((float *)s->pc)[0];
            v.y = m.y + ((float *)s->pc)[1];
            v.z = m.z + func_08988E4C(ang) * ((float *)s->pc)[0];
            g_Camera->f330 = v;
            g_Camera->f48 |= 0x20;
        }
        s->pc += 2;
        break;
    }
    case 39: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1] * 0.017453292f;
        v.y = ((float *)s->pc)[2] * 0.017453292f;
        v.z = ((float *)s->pc)[3] * 0.017453292f;
        g_Camera->f380 = v;
        s->pc += 4;
        break;
    }
    case 40: {
        int *a;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        g_Camera->f3B8 = *a;
        break;
    }
    case 41: {
        int *a;
        Obj *o;
        int *p;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        o = FieldObj_FindByName(s->pc + 2, *a);
        if (o) {
            float ang = o->ang;
            Vec3WA v;
            v.x = o->x + func_08988F74(ang) * ((float *)s->pc)[0];
            v.y = o->y + ((float *)s->pc)[1];
            v.z = o->z + func_08988E4C(ang) * ((float *)s->pc)[0];
            g_Camera->f4B0 = v;
            g_Camera->f48 |= 0x20;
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
        Obj *o;
        int *p;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        o = FieldObj_FindByName(s->pc + 2, *a);
        if (o) {
            float ang = o->ang;
            Vec3WA v;
            v.x = o->x + func_08988F74(ang) * ((float *)s->pc)[0];
            v.y = o->y + ((float *)s->pc)[1];
            v.z = o->z + func_08988E4C(ang) * ((float *)s->pc)[0];
            g_Camera->f4C0 = v;
            g_Camera->f48 |= 0x20;
        }
        p = s->pc;
        {
            int n = strlen((const char *)(p + 2)) + 1;
            s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + 2 * sizeof(int)));
        }
        break;
    }
    case 43:
        if (g_Camera) GameCamera_HaltShake(g_Camera);
        s->pc += 1;
        break;
    case 44:
        {
            float a = ((float *)s->pc)[1];
            if (g_Camera) GameCamera_SetNear(g_Camera, a);
        }
        s->pc += 2;
        break;
    case 45:
        {
            float a = ((float *)s->pc)[1];
            if (g_Camera) GameCamera_SetFar(g_Camera, a);
        }
        s->pc += 2;
        break;
    case 46:
        if (g_Camera) GameCamera_SetNear(g_Camera, 0.4f);
        s->pc += 1;
        break;
    case 47:
        if (g_Camera) GameCamera_SetFar(g_Camera, 10000.0f);
        s->pc += 1;
        break;
    case 48: {
        float x = ((float *)s->pc)[1];
        float y = ((float *)s->pc)[2];
        float z = ((float *)s->pc)[3];
        void *act = Actor_FindByName(s->pc + 4);
        if (act) {
            Vec3WA v;
            v.x = Actor_BackupPos(act)[0] + x;
            v.y = Actor_BackupPos(act)[1] + y;
            v.z = Actor_BackupPos(act)[2] + z;
            GameCamera_SetMode(g_Camera, 5, 0);
            g_Camera->f340 = v;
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
        void *act = Actor_FindByName(s->pc + 4);
        if (act) {
            Vec3WA v;
            v.x = Actor_BackupPos(act)[0] + x;
            v.y = Actor_BackupPos(act)[1] + y;
            v.z = Actor_BackupPos(act)[2] + z;
            g_Camera->f330 = v;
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
        GameCamera_SetFovNow(g_Camera, ((float *)s->pc)[1] * 0.017453292f);
        s->pc += 2;
        break;
    case 51:
        GameCamera_SetRollNow(g_Camera, ((float *)s->pc)[1]);
        s->pc += 2;
        break;
    case 52: {
        Flags *fl;
        GameCamera_ApplyToCamera(g_Camera);
        GameCamera_BuildView(g_Camera);
        GameCamera_BuildProjection(g_Camera);
        GameCamera_ApplyView(g_Camera);
        GameCamera_ApplyProjection(g_Camera);
        g_Camera->f48 |= 0x20;
        fl = &g_Camera->f50;
        if (fl) {
            fl->Set(1);
            fl->Set(2);
        }
        s->pc += 1;
        break;
    }
    case 53:
        g_Camera->f48 |= 0x80;
        s->pc += 1;
        break;
    }
    return s->pc;
}
