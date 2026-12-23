#include "game/vec.h"

struct __attribute__((aligned(16))) Vec {
    float x, y, z, w;
    Vec() {}
    Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {}
    Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct S3F0 { char p[0x10C]; float f10C; float Get() { return f10C; } };
struct Pl {
    char pad0[0x14];
    int kind;
    char pad1[0x4];
    unsigned int f1C;
    char pad2[0x8];
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
    unsigned int f3C;
    unsigned int f40;
    char pad3[0x8];
    unsigned int f4C;
    char pad4[0x30];
    int f80;
    int f84;
    char pad5[0x50];
    int fD8;
    int fDC;
    int fE0;
    int fE4;
    char pad6[0x158];
    int f240;
    int f244;
    int f248;
    int f24C;
    char pad7[0x194];
    int f3E4;
    char pad8a[0x8];
    S3F0 f3F0;
    char pad8b[0xB0];
    unsigned char f5B0;
    char pad9[0x32B];
    unsigned int * f8DC;
    char pad10[0x4C];
    struct Pl * f92C;
    struct Pl * f930;
    struct Pl * f934;
    char pad11[0x18];
    int f950;
    char pad12[0xCC];
    Vec3WA pos;
    char pad13[0x1144];
    int f1B74;
    int f1B78;
    int f1B7C;
    int f1B80;
    int f1B84;
    int f1B88;
    char pad14[0x4];
    int f1B90;
    char pad15[0xC];
    struct Pl * f1BA0;
    char pad16[0x1C];
    int f1BC0;
    char pad17[0x14];
    float f1BD8;
    float f1BDC;
    void Set5B0(bool v) { f5B0 = v; }
};
struct Script { char p0[8]; int *pc; char pC[0x70 - 0xC]; int res; int res2; };
struct FieldCfg { char p[0xC]; Pl *player; };
struct Hit { char p[0xE8]; void *fE8; };
struct Sub35 { char p[0x1C]; unsigned int f1C; char p20[0x38 - 0x20]; int f38; };
extern "C" FieldCfg D_08B5D290;
extern "C" int *Script_ReadOpOperand(Script *s, int *pc, int **a);
extern "C" int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);
extern "C" int *Script_ReadOperand(Script *s, int *pc, int **a);
extern "C" void Vfpu_Vec3Sub(Vec *, const Vec3WA *, const Vec3WA *);
extern "C" void Vfpu_Vec3Normalize(Vec *, const Vec3WA *);
inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec r; Vfpu_Vec3Sub(&r, &a, &b); o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Normalize(Vec3WA &o, const Vec3WA &v) { Vec r; Vfpu_Vec3Normalize(&r, &v); o.x = r.x; o.y = r.y; o.z = r.z; }
extern "C" void Chara_InitCommon(void);
extern "C" void Proc_UpdateInput(void);
extern "C" void Proc_UpdateAnimations(void);
extern "C" void Proc_UpdatePositions(void);
extern "C" void Proc_UpdateCollisions(void);
extern "C" void Proc_Render3D(void);
extern "C" void *Chara_LoadModel(void *, void *, int, int, int, int, void *, short, void *, int, int, void *, void *, void *, void *);
extern "C" void func_08826D0C(Pl *p, int a);
extern "C" void func_088271B0(Pl *p, int a);
extern "C" int func_08826B4C(Pl *p);
extern "C" int func_088270A0(Pl *p);
extern "C" int func_08805B2C(void);
extern "C" void func_0880BAC0(Pl *p, int a, int b, int c, int d);
extern "C" int func_0881F7C0(Pl *p);
extern "C" void func_08809A38(Pl *p, int a);
extern "C" int func_08804E48(int a, int b);
extern "C" void func_0880AA50(Pl *p);
extern "C" void func_0880A838(Pl *p, int a, int b, int c);
extern "C" int func_088337EC(int a, int b);
extern "C" void func_0881AFD4(Pl *p, int a);
extern "C" void func_0880BAA8(Pl *p, int a, int b, int c, int d);
extern "C" void func_0881F5D4(int a, int b);
extern "C" void func_0881F6C4(int a, int b);
extern "C" void func_0882220C(Pl *p, int a, int b, float f);
extern "C" Sub35 *func_08821070(Pl *p);
extern "C" void Actor_GetPos(Pl *p, Vec3WA *o);
extern "C" float sceVfpuScalarAtan2(float a, float b);
extern "C" void Actor_SetRotY(Pl *p, float f);
extern "C" void Actor_TurnTowardPosition(Pl *p, Vec3WA *o, float f);
extern "C" float func_08822E94(Pl *p, int a);
extern "C" float Actor_GetYaw(Pl *p);
extern "C" void func_0880A5B8(Pl *p, float a, float b);
extern "C" int func_0880A730(Pl *p);
extern "C" void Actor_SetHands(Pl *p, int a, int b, int c);
extern "C" void func_088223E0(Pl *p, int a, Vec3WA *o, float x, float y, float z);
extern "C" void Actor_SetPosVec(Pl *p, Vec3WA *o);
extern "C" float func_0882129C(Pl *p, int a, float f);
extern "C" void Actor_ShowWeapon(Pl *p, int a, int b);
extern "C" short SkillData_Get18(int a);
extern "C" void func_08817E04(Pl *p, int a, int b);
extern "C" void *func_0896173C(float f);
extern "C" int func_088F60A0(void *a, Vec3WA *b, Vec3WA *c, int d, Vec3WA *e, Vec3WA *f, int g);
extern "C" int func_08829CB8(Pl *p);
extern "C" Hit *func_088DBA64(Vec3WA *p, int a, int b, int c);
extern "C" int func_088DB59C(void *a, int b);
extern "C" void func_0881BA84(Pl *p, int a, int b);
extern "C" void func_0881BA5C(Pl *p);
extern "C" void DungeonDamage_Show(Vec3WA *p, int a, int b, int c, int d);
extern "C" int func_08822230(Pl *p, Pl *q);
extern "C" int func_08821F2C(int a);
extern "C" int func_0895B194(Pl *p, int a, int b, int c, float f);
extern "C" void func_08816DDC(unsigned char a);
#define PL (D_08B5D290.player)
inline int PickId(int k) { int id = 0x11F4004; if (k == 0x61 || k == 0x70) id = 0x11F4005; return id; }
inline void GetNodeR(Pl *t, int k, Vec3WA &o, float a, float b, float c) { func_088223E0(t, k, &o, a, b, c); }
inline float Arg(Script *s, int k) { return ((float *)s->pc)[k]; }
extern "C" int *ScriptOp_Proc(Script *s)
{
    int *a;
    int *b;
    int *c;
    int *d;
    float *fb;
    int r;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        Chara_InitCommon();
        s->pc += 1;
        break;
    case 1:
        Proc_UpdateInput();
        s->pc += 1;
        break;
    case 2:
        Proc_UpdateAnimations();
        s->pc += 1;
        break;
    case 3:
        Proc_UpdatePositions();
        s->pc += 1;
        break;
    case 4:
        Proc_UpdateCollisions();
        s->pc += 1;
        break;
    case 5:
        Proc_Render3D();
        s->pc += 1;
        break;
    case 6:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        Chara_LoadModel((void *)*a, (void *)*b, *c, -1, -1, 1, 0, 1, 0, -1, 1, 0, 0, 0, 0);
        break;
    case 7:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) func_08826D0C(PL, *a);
        break;
    case 8:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) func_088271B0(PL, *a);
        break;
    case 9:
        s->res2 = PL ? (s->res = func_08826B4C(PL)) : (s->res = 0);
        s->pc += 1;
        break;
    case 10:
        s->res2 = PL ? (s->res = func_088270A0(PL)) : (s->res = 0);
        s->pc += 1;
        break;
    case 11:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) {
            PL->f2C = *a;
            PL->f30 = -1;
            PL->f1C |= 0x100000;
        }
        return 0;
    case 12:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) {
            PL->f34 = *a;
            PL->f1C |= 2;
        }
        break;
    case 13:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) {
            PL->f38 = *a;
            PL->f1C |= 0x200;
        }
        break;
    case 14:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->f930) {
            r = PL->f930->f3C & *a;
            s->res = r;
            s->res2 = r;
        }
        break;
    case 15:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->f934) {
            r = PL->f934->f3C & *a;
            s->res = r;
            s->res2 = r;
        }
        break;
    case 16:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) {
            PL->f84 = func_08805B2C();
            PL->f80 = *a;
        }
        break;
    case 17:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        if (PL) func_0880BAC0(PL, *c, *a, -1, *b);
        break;
    case 18: {
        if (PL) func_08809A38(PL, func_0881F7C0(PL));
        s->pc += 1;
        break;
    }
    case 19:
        s->res2 = PL ? (s->res = func_08804E48(PL->f1B74, PL->f1B78)) : (s->res = 0);
        s->pc += 1;
        break;
    case 20:
        if (PL) func_0880AA50(PL);
        s->pc += 1;
        break;
    case 21:
        if (PL) {
            PL->f40 |= 0x10000;
            func_0880A838(PL, 1, 0xFFFFFF, 0x10);
            PL->fE0 = 0x96;
        }
        s->pc += 1;
        break;
    case 22:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->fE4) {
            s->res = 1;
            s->res2 = 1;
        }
        s->pc += 1;
        break;
    case 23:
        s->res = 0;
        s->res2 = 0;
        if (PL) {
            r = func_088337EC(PL->f1B90, PL->kind);
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    case 24:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        if (PL && PL->f934) func_0880BAC0(PL->f934, *c, *a, -1, *b);
        break;
    case 25:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) func_0881AFD4(PL, *a);
        break;
    case 26:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        if (PL) func_0880BAA8(PL, *a, *b, *c, *d);
        break;
    case 27:
        if (PL) func_0881F5D4(PL->f1B74, PL->f1B78);
        s->pc += 1;
        break;
    case 28:
        if (PL) func_0881F6C4(PL->f1B84, PL->f1B88);
        s->pc += 1;
        break;
    case 29:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->f930) {
            r = PL->f930->f40 & *a;
            s->res = r;
            s->res2 = r;
        }
        break;
    case 50:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL) {
            func_0882220C(PL, *a, *b, 0.0f);
            *PL->f8DC |= 4;
        }
        break;
    case 51:
        if (!PL) return 0;
        if (!(*PL->f8DC & 2)) return 0;
        s->pc += 1;
        break;
    case 52:
        s->res2 = PL ? (s->res = *PL->f8DC & 2) : (s->res = 0);
        s->pc += 1;
        break;
    case 53: {
        Sub35 *o;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL && (o = func_08821070(PL)) != 0) {
            o->f38 = *a;
            o->f1C |= 0x200;
        }
        break;
    }
    case 54:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, (int **)&fb);
        s->res = 0;
        s->res2 = 0;
        if (PL) {
            switch (*a) {
            case 0:
                {
                    float f = func_08822E94(PL, 0) * 57.29578f;
                    Pl *p = PL;
                    func_0880A5B8(p, f + Actor_GetYaw(p) * 57.29578f, *fb);
                    s->res = 1;
                    s->res2 = 1;
                }
                break;
            case 1:
                {
                    if (PL->f92C) {
                        Vec3WA t;
                        Vec3WA *pt = &t;
                        Vec3WA p;
                        Vec3WA q;
                        Actor_GetPos(PL, &p);
                        Actor_GetPos(PL->f92C, &q);
                        Sub(t, q, p);
                        p = t;
                        Normalize(t, p);
                        p = t;
                        float ang = sceVfpuScalarAtan2(p.x, p.z);
                        Actor_SetRotY(PL, ang);
                        s->res = 1;
                        s->res2 = 1;
                    }
                }
                break;
            case 2:
                {
                    if (PL->f1BA0) {
                        Vec3WA q;
                        Actor_GetPos(PL->f1BA0, &q);
                        Actor_TurnTowardPosition(PL, &q, *fb);
                        s->res = 1;
                        s->res2 = 1;
                    }
                }
                break;
            case 3:
                {
                    Pl *o = PL->f930;
                    if (o && o->f92C) {
                        Vec3WA t;
                        Vec3WA *pt = &t;
                        Vec3WA p;
                        Vec3WA q;
                        Actor_GetPos(PL, &p);
                        Actor_GetPos(o->f92C, &q);
                        Sub(t, q, p);
                        p = t;
                        Normalize(t, p);
                        p = t;
                        float ang = sceVfpuScalarAtan2(p.x, p.z);
                        Actor_SetRotY(PL, ang);
                        s->res = 1;
                        s->res2 = 1;
                    }
                }
                break;
            case 4:
                {
                    if (PL->f930) {
                        Vec3WA t;
                        Vec3WA *pt = &t;
                        Vec3WA p;
                        Vec3WA q;
                        Actor_GetPos(PL, &p);
                        Actor_GetPos(PL->f930, &q);
                        Sub(t, q, p);
                        p = t;
                        Normalize(t, p);
                        p = t;
                        float ang = sceVfpuScalarAtan2(p.x, p.z);
                        Actor_SetRotY(PL, ang);
                        s->res = 1;
                        s->res2 = 1;
                    }
                }
                break;
            case 5:
                {
                    if (PL->f934) {
                        Vec3WA q;
                        Actor_GetPos(PL->f934, &q);
                        Actor_TurnTowardPosition(PL, &q, *fb);
                        s->res = 1;
                        s->res2 = 1;
                    }
                }
                break;
            }
        }
        break;
    case 55:
        if (PL) {
            if (!func_0880A730(PL)) return 0;
        }
        s->pc += 1;
        break;
    case 56:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL) Actor_SetHands(PL, *a, *b, 0);
        break;
    case 57: {
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        float *pf = (float *)s->pc;
        if (PL) {
            Vec3WA o;
            func_088223E0(PL, *a, &o, pf[0], pf[1], pf[2]);
            Actor_SetPosVec(PL, &o);
            pf = (float *)s->pc;
        }
        s->pc = (int *)(pf + 3);
        break;
    }
    case 58: {
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        float *pf = (float *)s->pc;
        if (PL) {
            float ang = func_0882129C(PL, *a, *pf * 0.017453292f);
            Actor_SetRotY(PL, ang);
            pf = (float *)s->pc;
        }
        s->pc = (int *)(pf + 1);
        break;
    }
    case 59:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL) {
            if (PL->f28 == -1) func_0882220C(PL, *a, *b, 0.0f);
            else func_0882220C(PL, *a, PL->f28, 0.0f);
        }
        break;
    case 60:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 61:
        s->res2 = PL ? (s->res = PL->f240) : (s->res = 0);
        s->pc += 1;
        break;
    case 62:
        s->res2 = PL ? (s->res = PL->f248) : (s->res = 0);
        s->pc += 1;
        break;
    case 63:
        s->res2 = PL ? (s->res = PL->f24C) : (s->res = 0);
        s->pc += 1;
        break;
    case 64:
        s->res2 = PL ? (s->res = PL->f244) : (s->res = 0);
        s->pc += 1;
        break;
    case 65:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->f930) {
            r = PL->f930->f240;
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    case 66:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->f930) {
            r = PL->f930->f248;
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    case 67:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->f930) {
            r = PL->f930->f24C;
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    case 68:
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->f930) s->res2 = s->res = PL->f930->f244;
        s->pc += 1;
        break;
    case 69:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        { Pl *p = PL; S3F0 *q = &p->f3F0; if (p) { float f = q->f10C; func_0882220C(p, *a, *b, f); } }
        break;
    case 70:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL) Actor_ShowWeapon(PL, *a, *b);
        break;
    case 71: {
        if (PL) func_0882220C(PL, -1, SkillData_Get18(PL->f1B84), 0.0f);
        s->pc += 1;
        break;
    }
    case 72:
        s->res2 = PL ? (s->res = PL->f1B84) : (s->res = 0);
        s->pc += 1;
        break;
    case 73:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL) func_08817E04(PL, *a, *b);
        break;
    case 74:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) PL->fD8 = *a;
        break;
    case 75:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL) func_08817E04(PL, *a, *b);
        break;
    case 76:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) PL->fDC = *a;
        break;
    case 77:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (PL) {
            if (*a) *PL->f8DC |= 4;
            else *PL->f8DC &= ~4;
        }
        break;
    case 96:
        if (PL) {
            if (PL->f934) {
                Vec3WA pa;
                Vec3WA pb;
                Vec3WA pf;
                Vec3WA pe;
                Actor_GetPos(PL, &pa);
                  GetNodeR(PL->f934, 3, pb, Arg(s, 1), 0.0f, 0.0f);
                pa.y += 0.5f;
                pb.y += 0.5f;
                r = func_088F60A0(func_0896173C(pa.y), &pa, &pb, 2, &pe, &pf, 0);
                s->res = r;
                s->res2 = r;
            } else {
                s->res = 0;
                s->res2 = 0;
            }
        }
        s->pc += 2;
        break;
    case 100:
        r = 0;
        if (PL) {
            r = s->res = func_08829CB8(PL);
        }
        s->res2 = r;
        s->pc += 1;
        break;
    case 101:
        if (PL) {
            Hit *h = func_088DBA64(&PL->pos, 0x1000, 0x10020, 0);
            if (h) {
                r = func_088DB59C(h->fE8, 1);
                s->res = r;
                s->res2 = r;
                if (r) {
                    PL->f3E4++;
                    PL->f4C |= 8;
                }
            }
        }
        s->pc += 1;
        break;
    case 102:
        if (PL) {
            func_0881BA84(PL, PL->f950, 0);
            func_0881BA5C(PL);
        }
        s->pc += 1;
        break;
    case 103:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (PL) {
            Pl *t;
            int k;
            int id;
            if (*a) {
                if (!PL->f934) break;
                k = *b;
                t = PL->f934;
            } else {
                k = *b;
                t = PL;
            }
            id = 0;
            switch (k) {
            case 0:
                id = t->f1B7C;
                break;
            case 1:
                id = t->f1B80;
                break;
            }
            if (id != -1) {
                Vec3WA v = t->pos;
                v.y += 0.35f;
                DungeonDamage_Show(&v, id, -1, 0, *b);
            }
        }
        break;
    case 104: {
        s->res = 0;
        s->res2 = 0;
        if (PL && PL->f92C) { if (func_08822230(PL, PL->f92C) == 2) { s->res = 1; s->res2 = 1; } }
        s->pc += 1;
        break;
    }
    case 105:
        { int v = s->pc[1]; if (PL) PL->Set5B0(v != 0); }
        s->pc += 2;
        break;
    case 106:
        if (PL) { Pl *p = PL; if (p->f1BC0 == 0) { int id = -1; id = PickId(func_08821F2C(p->kind)); if (id != -1) p->f1BC0 = func_0895B194(p, id, 0x385, 3, -1.0f); } }
        s->pc += 1;
        break;
    case 107:
        if (PL) PL->f1BDC = PL->f1BD8;
        s->pc += 1;
        break;
    case 108:
        if (PL) PL->f1BDC = 1.0f;
        s->pc += 1;
        break;
    case 109:
        func_08816DDC(s->pc[1] != 0);
        s->pc += 2;
        break;
    }
    return s->pc;
}
