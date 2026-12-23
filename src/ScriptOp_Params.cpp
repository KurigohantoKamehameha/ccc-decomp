#include "game/vec.h"

struct __attribute__((aligned(16))) Vec {
    float x, y, z, w;
    Vec() {}
    Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {}
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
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
struct Script { char p0[8]; union { int *pc; char *str; }; char pC[0x70 - 0xC]; int res; int res2; };
struct __attribute__((aligned(16))) Mtx { char p[0x30]; float x, y, z; };
struct Obj { char p[0x170]; float x, y, z; char p17C[0x194 - 0x17C]; float ang; };
extern "C" Cam *D_08A27468;
extern "C" int *Script_ReadOpOperand(Script *s, int *pc, int **a);
extern "C" int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);
extern "C" unsigned int strlen(const char *s);
extern "C" void Vfpu_Vec3Sub(Vec *, const Vec *, const Vec *);
extern "C" void Vfpu_Vec3Normalize(Vec *, const Vec *);
inline void Sub(Vec &o, const Vec &a, const Vec &b) { Vec r; Vfpu_Vec3Sub(&r, &a, &b); o = r; }
inline void Normalize(Vec &o, const Vec &v) { Vec r; Vfpu_Vec3Normalize(&r, &v); o = r; }
extern "C" void func_0882C544(Cam *c, float f);
extern "C" void func_0882C6D8(Cam *c, Vec *v, float f);
extern "C" unsigned char func_0882D318(Cam *c);
extern "C" void func_0882D30C(Cam *c);
extern "C" void func_0882FBE0(Cam *c, int a, int b);
extern "C" int func_0882C85C(Cam *c, int a);
extern "C" void func_0882C928(Cam *c);
extern "C" void func_0882DDF8(Cam *c, int a, int b, float f, float g);
extern "C" int func_0882DFE4(Cam *c);
extern "C" void func_0882E02C(Cam *c, int a, float f, int b, float g, int d, float h);
extern "C" int func_0882E054(Cam *c);
extern "C" void func_0882E114(Cam *c, float f);
extern "C" void func_0882E168(Cam *c, int a, float f);
extern "C" void func_0882C5A0(Cam *c, int a, float f);
extern "C" void func_0882DF44(Cam *c);
extern "C" void func_0882DED4(Cam *c, int a, int b, float f, float g, float h, float i, float j, float k);
extern "C" void *Actor_FindByName(int *name);
extern "C" float Actor_GetYaw(void *a);
extern "C" void func_088FCF98(void *a, int b, Mtx *m);
extern "C" float func_08988F74(float f);
extern "C" float func_08988E4C(float f);
extern "C" Obj *func_088DB760(int *name, int a);
extern "C" void func_0882E1F0(Cam *c, float f);
extern "C" void func_0882E20C(Cam *c, float f);
extern "C" float *Actor_BackupPos(void *a);
extern "C" void func_0882C564(Cam *c, float f);
extern "C" void func_0882E12C(Cam *c, float f);
extern "C" void func_0882E088(Cam *c);
extern "C" void func_0882C50C(Cam *c);
extern "C" void func_0882C528(Cam *c);
extern "C" void func_0882E300(Cam *c);
extern "C" void func_0882E31C(Cam *c);
inline bool Check() { Target *tg = D_08A27468->f55C; if (tg) return (float)tg->f84 <= D_08A27468->f558; return true; }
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
        D_08A27468->f340 = v;
        D_08A27468->f48 |= 0x20;
        s->pc += 4;
        break;
    }
    case 1: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        D_08A27468->f330 = v;
        D_08A27468->f48 |= 0x20;
        s->pc += 4;
        break;
    }
    case 2:
        func_0882C544(D_08A27468, ((float *)s->pc)[1] * 0.017453292f);
        D_08A27468->f48 |= 0x20;
        s->pc += 2;
        break;
    case 3: {
        float a = ((float *)s->pc)[1];
        Vec d;
        Vec n;
        Sub(d, *(Vec *)&D_08A27468->f330, *(Vec *)&D_08A27468->f340);
        Normalize(n, d);
        func_0882C6D8(D_08A27468, &n, a);
        s->pc += 2;
        break;
    }
    case 5: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        D_08A27468->f490 = v;
        D_08A27468->f48 |= 0x20;
        s->pc += 4;
        break;
    }
    case 6: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        D_08A27468->f4A0 = v;
        D_08A27468->f48 |= 0x20;
        s->pc += 4;
        break;
    }
    case 7: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        D_08A27468->f4B0 = v;
        D_08A27468->f48 |= 0x20;
        s->pc += 4;
        break;
    }
    case 8: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        D_08A27468->f4C0 = v;
        D_08A27468->f48 |= 0x20;
        s->pc += 4;
        break;
    }
    case 9:
        D_08A27468->f4D4 = s->pc[1];
        D_08A27468->f48 |= 0x20;
        s->pc += 2;
        break;
    case 10: {
        int v;
        if (s->pc[1] == 0) v = 0;
        else if (s->pc[1] == 1) v = 1;
        else v = 2;
        D_08A27468->f4D8 = v;
        D_08A27468->f48 |= 0x20;
        s->pc += 2;
        break;
    }
    case 11:
        if (!func_0882D318(D_08A27468)) return 0;
        s->pc += 1;
        break;
    case 12:
        func_0882D30C(D_08A27468);
        s->pc += 1;
        break;
    case 13: {
        int *a;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_0882FBE0(D_08A27468, *a, 0);
        break;
    }
    case 14: {
        int *a;
        int *b;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        D_08A27468->f3BC = *b;
        D_08A27468->f48 |= 0x20;
        break;
    }
    case 15: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        D_08A27468->f3C0 = v;
        D_08A27468->f48 |= 0x20;
        s->pc += 4;
        break;
    }
    case 16:
        func_0882FBE0(D_08A27468, D_08A27468->f324, 0);
        s->pc += 1;
        break;
    case 17: {
        int *a;
        int r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_0882C85C(D_08A27468, *a);
        s->res = r;
        s->res2 = r;
        break;
    }
    case 18:
        func_0882C928(D_08A27468);
        s->pc += 1;
        break;
    case 19: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        D_08A27468->f370 = v;
        s->pc += 4;
        break;
    }
    case 20: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        D_08A27468->f360 = v;
        s->pc += 4;
        break;
    }
    case 21:
        {
            float x = ((float *)s->pc)[1];
            float y = ((float *)s->pc)[2];
            D_08A27468->f3A8 = x;
            D_08A27468->f3AC = y;
        }
        D_08A27468->f48 |= 0x20;
        s->pc += 3;
        break;
    case 22:
        func_0882DDF8(D_08A27468, s->pc[1], s->pc[2], ((float *)s->pc)[3], ((float *)s->pc)[4]);
        s->pc += 5;
        break;
    case 23:
        if (func_0882DFE4(D_08A27468)) return 0;
        s->pc += 1;
        break;
    case 24:
        t.x = D_08A27468->f340.x;
        t.y = D_08A27468->f340.y;
        t.z = D_08A27468->f340.z;
        D_08A27468->f490 = t;
        D_08A27468->f48 |= 0x20;
        t.x = D_08A27468->f330.x;
        t.y = D_08A27468->f330.y;
        t.z = D_08A27468->f330.z;
        D_08A27468->f4A0 = t;
        D_08A27468->f48 |= 0x20;
        s->pc += 1;
        break;
    case 25: {
        int *a;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        D_08A27468->f3D0 = *a;
        break;
    }
    case 26:
        func_0882E02C(D_08A27468, s->pc[1], ((float *)s->pc)[2], s->pc[3], ((float *)s->pc)[4], s->pc[5], ((float *)s->pc)[6]);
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
        func_0882E02C(D_08A27468, n1, r1, n2, r2, n3, r3);
        s->pc += 7;
        break;
    }
    case 28:
        if (func_0882E054(D_08A27468)) return 0;
        s->pc += 1;
        break;
    case 29:
        func_0882E114(D_08A27468, ((float *)s->pc)[1]);
        D_08A27468->f48 |= 0x20;
        s->pc += 2;
        break;
    case 30:
        {
            float a = ((float *)s->pc)[1];
            func_0882E168(D_08A27468, s->pc[2], a);
        }
        s->pc += 3;
        break;
    case 31:
        {
            float a = ((float *)s->pc)[1];
            func_0882C5A0(D_08A27468, s->pc[2], a);
        }
        s->pc += 3;
        break;
    case 32: {
        int *a;
        int v;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        v = *a;
        if (v == 13 || v == 1) {
            D_08A27468->f48 |= 0x10;
            D_08A27468->f3D4 = 5;
        }
        D_08A27468->f324 = D_08A27468->f320;
        D_08A27468->f320 = v;
        func_0882DF44(D_08A27468);
        break;
    }
    case 33:
        D_08A27468->Set560(s->pc[1] != 0);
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
        D_08A27468->f48 |= *a;
        break;
    }
    case 36:
        func_0882DED4(D_08A27468, 4, s->pc[1], ((float *)s->pc)[2], ((float *)s->pc)[3], ((float *)s->pc)[4], ((float *)s->pc)[5], ((float *)s->pc)[6], ((float *)s->pc)[7]);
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
            func_088FCF98((char *)act + 0x3F0, 2, &m);
            v.x = m.x + func_08988F74(ang) * ((float *)s->pc)[0];
            v.y = m.y + ((float *)s->pc)[1];
            v.z = m.z + func_08988E4C(ang) * ((float *)s->pc)[0];
            D_08A27468->f340 = v;
            D_08A27468->f48 |= 0x20;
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
            func_088FCF98((char *)act + 0x3F0, 2, &m);
            v.x = m.x + func_08988F74(ang) * ((float *)s->pc)[0];
            v.y = m.y + ((float *)s->pc)[1];
            v.z = m.z + func_08988E4C(ang) * ((float *)s->pc)[0];
            D_08A27468->f330 = v;
            D_08A27468->f48 |= 0x20;
        }
        s->pc += 2;
        break;
    }
    case 39: {
        Vec3WA v;
        v.x = ((float *)s->pc)[1] * 0.017453292f;
        v.y = ((float *)s->pc)[2] * 0.017453292f;
        v.z = ((float *)s->pc)[3] * 0.017453292f;
        D_08A27468->f380 = v;
        s->pc += 4;
        break;
    }
    case 40: {
        int *a;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        D_08A27468->f3B8 = *a;
        break;
    }
    case 41: {
        int *a;
        Obj *o;
        int *p;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        o = func_088DB760(s->pc + 2, *a);
        if (o) {
            float ang = o->ang;
            Vec3WA v;
            v.x = o->x + func_08988F74(ang) * ((float *)s->pc)[0];
            v.y = o->y + ((float *)s->pc)[1];
            v.z = o->z + func_08988E4C(ang) * ((float *)s->pc)[0];
            D_08A27468->f4B0 = v;
            D_08A27468->f48 |= 0x20;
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
        o = func_088DB760(s->pc + 2, *a);
        if (o) {
            float ang = o->ang;
            Vec3WA v;
            v.x = o->x + func_08988F74(ang) * ((float *)s->pc)[0];
            v.y = o->y + ((float *)s->pc)[1];
            v.z = o->z + func_08988E4C(ang) * ((float *)s->pc)[0];
            D_08A27468->f4C0 = v;
            D_08A27468->f48 |= 0x20;
        }
        p = s->pc;
        {
            int n = strlen((const char *)(p + 2)) + 1;
            s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + 2 * sizeof(int)));
        }
        break;
    }
    case 43:
        if (D_08A27468) func_0882DF44(D_08A27468);
        s->pc += 1;
        break;
    case 44:
        {
            float a = ((float *)s->pc)[1];
            if (D_08A27468) func_0882E1F0(D_08A27468, a);
        }
        s->pc += 2;
        break;
    case 45:
        {
            float a = ((float *)s->pc)[1];
            if (D_08A27468) func_0882E20C(D_08A27468, a);
        }
        s->pc += 2;
        break;
    case 46:
        if (D_08A27468) func_0882E1F0(D_08A27468, 0.4f);
        s->pc += 1;
        break;
    case 47:
        if (D_08A27468) func_0882E20C(D_08A27468, 10000.0f);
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
            func_0882FBE0(D_08A27468, 5, 0);
            D_08A27468->f340 = v;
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
            D_08A27468->f330 = v;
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
        func_0882C564(D_08A27468, ((float *)s->pc)[1] * 0.017453292f);
        s->pc += 2;
        break;
    case 51:
        func_0882E12C(D_08A27468, ((float *)s->pc)[1]);
        s->pc += 2;
        break;
    case 52: {
        Flags *fl;
        func_0882E088(D_08A27468);
        func_0882C50C(D_08A27468);
        func_0882C528(D_08A27468);
        func_0882E300(D_08A27468);
        func_0882E31C(D_08A27468);
        D_08A27468->f48 |= 0x20;
        fl = &D_08A27468->f50;
        if (fl) {
            fl->Set(1);
            fl->Set(2);
        }
        s->pc += 1;
        break;
    }
    case 53:
        D_08A27468->f48 |= 0x80;
        s->pc += 1;
        break;
    }
    return s->pc;
}
