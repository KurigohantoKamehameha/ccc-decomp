struct __attribute__((aligned(16))) V4 { float x, y, z; int w; };
typedef struct Script { char p0[8]; union { int *pc; char *str; }; char pC[0x70 - 0xC]; int res; int res2; char p78[0xD4 - 0x78]; struct Ctx *ctx; } Script;
typedef struct Ctx { char p[0x4C]; int *vars; } Ctx;
typedef struct Sub7C { char p[8]; int f8; } Sub7C;
typedef struct Obj1128 { char p[0x7C]; Sub7C *f7C; } Obj1128;
typedef struct Unit { int f0; struct Unit *f4; struct Unit *f8; char pC[4]; void *f10; int f14; char p18[0x30 - 0x18]; V4 f30; char p40[0xD0 - 0x40]; V4 fD0; char pE0[0x10C - 0xE0]; unsigned int f10C; char p110[0x1128 - 0x110]; Obj1128 *f1128; } Unit;
typedef struct Side { char p[0xD0]; int fD0; char rest[0x10C - 0xD4]; } Side;
typedef struct Battle { char p[0xF4]; Unit *units[4]; Side sides[2]; } Battle;
typedef struct { char p[0x14]; int f14; } Actor;
extern void *D_08A27468;
extern char D_08A1ED28[1], D_08A1ED3C[1];
extern "C" int Script_Arg(Script *s, int a);
extern "C" int *Script_ReadOpOperand(Script *s, int *pc, int **a);
extern "C" int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);
extern "C" int *Script_ReadOperand(Script *s, int *pc, int **a);
extern "C" unsigned int strlen(const char *s);
extern "C" void *memset(void *p, int c, unsigned int n);
extern "C" int sprintf(char *b, const char *f, ...);
extern "C" int rand(void);
extern "C" Battle *Battle_Get(void);
extern "C" void func_08846008(Unit *u, int a, int b);
extern "C" int func_08841B2C(Unit *u);
extern "C" void func_08841F10(Unit *u, int a, unsigned char b);
extern "C" void func_08841F24(Unit *u, int a, unsigned char b, int c);
extern "C" int func_088423AC(Unit *u);
extern "C" void func_088630F0(Unit *u, int a, int b, int c, int d, int e, int f, int g, int h);
extern "C" void func_08841454(Unit *u, unsigned char a, int b);
extern "C" void func_08841498(Unit *u, unsigned char a, int b);
extern "C" void func_088668E8(Unit *u, int a, int b, int c, int d, int e);
extern "C" void func_08866B28(Unit *u, int a, int b, int c, int d);
extern "C" void func_088671D0(Unit *u, int a, unsigned char b, int c, int d);
extern "C" void func_088673F8(Unit *u, unsigned char a, int b, int c);
extern "C" void func_088674D0(Unit *u, int a, int b, int c);
extern "C" void func_088676D4(Unit *u, int a, int b);
extern "C" void func_08866EA0(Unit *u, int a, int b, int c, float f, float g, int d);
extern "C" void func_08867108(Unit *u, int a, int b, float f, float g, int c);
extern "C" void func_08867770(Unit *u, int a, int b, int c, int d);
extern "C" void func_08867998(Unit *u, int a, int b, int c);
extern "C" void func_08867A38(Unit *u, int a, int b, int c, int d, int e, int f, int g);
extern "C" void func_08867DA4(Unit *u, int a, int b, int c, int d, int e);
extern "C" void func_08865564(Unit *u, int a, int b, int c, int d, int e, int f, unsigned char g);
extern "C" void func_08867FA4(Unit *u, int a, float f, int b, int c);
extern "C" void func_088681C0(Unit *u, float f, int a, int b);
extern "C" void func_0886827C(Unit *u, int a, float f, int b, int c);
extern "C" void func_08868498(Unit *u, float f, int a, int b);
extern "C" void Actor_SetHands(int a, int b, int c, int d);
extern "C" void Actor_ShowWeapon(int a, int b, int c);
extern "C" void func_0880AFA0(int a, int b);
extern "C" void func_0880B0E8(int a, int b);
extern "C" void func_08868A08(Unit *u, int a, int b, int c, int d);
extern "C" void func_08868CA0(Unit *u, int a, int b, int c, int d);
extern "C" void func_08868F34(Unit *u, int a, int b, int c);
extern "C" void func_08869190(Unit *u, int a, int b, int c);
extern "C" int func_0884DC28(Battle *b);
extern "C" void func_088693E8(Unit *u, int a, int b, int c, int d, int e);
extern "C" void func_08869624(Unit *u, int a, int b, int c, int d);
extern "C" void func_088697D8(Unit *u, int a, int b, int c);
extern "C" void func_088699D4(Unit *u, int a, int b);
extern "C" void func_08869D04(Unit *u, int a, int b, int c, int d, int e, int f);
extern "C" void func_08869F48(Unit *u, int a, int b, int c, int d, int e);
extern "C" void func_088408E4(Unit *u);
extern "C" int func_08840AE0(Unit *u);
extern "C" void func_08840D88(Unit *u);
extern "C" void func_0886A0B0(Unit *u, int a, int b, int c, int d);
extern "C" void func_0886A2D0(Unit *u, int a, int b, int c);
extern "C" void func_0886A3A0(Unit *u, int a, int b, int c, int d);
extern "C" void func_0886A5C0(Unit *u, int a, int b, int c);
extern "C" void func_0886A6D4(Unit *u, int a, int b, int c, int d);
extern "C" void func_0886A8F4(Unit *u, int a, int b, int c);
extern "C" void func_0886A950(Unit *u, int a, int b, int c);
extern "C" void func_0886AB4C(Unit *u, int a, int b);
extern "C" void func_08849554(Unit *u, int a, int b);
extern "C" void func_0886AB94(Unit *u, int a, int b, int c, int d, float f, float g, float h);
extern "C" void func_0886AE1C(Unit *u, int a, int b, int c, float f, float g, float h);
extern "C" int func_08843B1C(Unit *u);
extern "C" void func_08868540(Unit *u, int a, float f, int b);
extern "C" void func_088687A4(Unit *u, int a, float f, int b);
extern "C" void func_0886B664(Unit *u, int a, float f, int b, int c);
extern "C" void func_0886B424(Unit *u, int a, int b, float f, int c, int d);
extern "C" void func_0886B900(Unit *u, int a, int b, int c, int d);
extern "C" void func_0886B6C8(Unit *u, int a, int b, int c, int d, int e);
extern "C" void func_0886BB80(Unit *u, int a, int b, int c, int d, int e);
extern "C" void func_0886B94C(Unit *u, int a, int b, int c, int d, int e, int f);
extern "C" void func_08867B60(Unit *u, int a, int b, int c, int d, float f, float g, float h);
extern "C" void func_08867E90(Unit *u, int a, int b, int c, float f, float g, float h);
extern "C" void Actor_ShowShape(int a, int *name, int b);
extern "C" void func_0884151C(Unit *u, int a, int b);
extern "C" int func_08841738(Unit *u);
extern "C" void func_0882DD54(void *c, int a, int b, float f);
extern "C" void func_0882DDB0(void *c);
extern "C" void func_0886BC0C(Unit *u, int a, int *name, int b, int c);
extern "C" char *Chara_GetSlot(int a);
extern "C" void func_088411DC(Unit *u, char *a, char *b);
extern "C" void func_08841408(Unit *u);
extern "C" void func_0883DD60(void *o, int a, unsigned char b);
extern "C" void func_0883DE3C(void *o, unsigned char a);
extern "C" int func_0883DDF8(void *o);
extern "C" void func_0883DE88(void *o, unsigned char a);
extern "C" void func_0886BED8(Unit *u, int a, unsigned char b, int c, int d);
extern "C" void func_0886C0E0(Unit *u, unsigned char a, int b, int c);
extern "C" void func_088432C4(Unit *u, int a);
extern "C" void func_08867C94(Unit *u, int a, int b, int c, int d);
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
#define F(k) (((float *)s->pc)[k])
inline Unit *UnitAt(Battle *b, int i) { if (i < 0 || i > 3) return 0; Unit **t = b->units; t += i; return *t; }
extern "C" int *ScriptOp_14(Script *s)
{
    int *a;
    int *b;
    int *c;
    int *d;
    int *e;
    int *f;
    int *g;
    int idx = s->ctx->vars ? *s->ctx->vars : 0;
    Unit *u = 0;
    Battle *bt = Battle_Get();
    if (bt) u = UnitAt(bt, idx);
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        V4 v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        u->f30 = v;
        s->pc += 4;
        break;
    }
    case 1:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_08846008(u, *a, 0);
        break;
    case 2:
        if (!func_08841B2C(u)) return 0;
        s->pc += 1;
        break;
    case 3:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        func_08841F10(u, *a, *b != 0);
        break;
    case 4: {
        int *p = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = p;
        func_08841F24(u, *a, *b != 0, *p);
        s->pc += 1;
        break;
    }
    case 5: {
        V4 v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        u->fD0 = v;
        s->pc += 4;
        break;
    }
    case 6:
        if (func_088423AC(u)) return 0;
        s->pc += 1;
        break;
    case 10: {
        int x1 = Script_Arg(s, s->pc[1]);
        int x2 = Script_Arg(s, s->pc[2]);
        int x3 = Script_Arg(s, s->pc[3]);
        int x4 = Script_Arg(s, s->pc[4]);
        int x5 = Script_Arg(s, s->pc[5]);
        int x6 = Script_Arg(s, s->pc[6]);
        int x7 = Script_Arg(s, s->pc[7]);
        func_088630F0(u, x1, x2, x3, x4, x5, x6, x7, Script_Arg(s, s->pc[8]));
        s->pc += 9;
        break;
    }
    case 11:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        int ol2282 = *a;
        u->f10C |= ol2282;
        break;
    case 12:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_08841454(u, 1, *a);
        break;
    case 13:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_08841454(u, 0, *a);
        break;
    case 14:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_08841498(u, 0, *a);
        break;
    case 30:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        func_088668E8(u, *a, *b, *c, *d, 0);
        break;
    case 31:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        func_08866B28(u, *a, *b, 0, 0);
        break;
    case 32:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        func_088671D0(u, *a, 0 != *b, *c, *d);
        break;
    case 33:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        int ol65806 = *a;
        func_088673F8(u, 0 != ol65806, *b, 0);
        break;
    case 34:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        func_088674D0(u, *a, *b, *c);
        break;
    case 35:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_088676D4(u, *a, 0);
        break;
    case 36:
        func_08866EA0(u, s->pc[1], s->pc[2], s->pc[3], F(4), F(5), s->pc[6]);
        s->pc += 7;
        break;
    case 37:
        func_08867108(u, s->pc[1], s->pc[2], F(3), F(4), s->pc[5]);
        s->pc += 6;
        break;
    case 38:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        func_08867770(u, *a, *b, *c, *d);
        break;
    case 39:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        func_08867998(u, *a, *b, 0);
        break;
    case 40:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        s->pc = Script_ReadOperand(s, s->pc, &e);
        s->pc = Script_ReadOperand(s, s->pc, &f);
        s->pc = Script_ReadOperand(s, s->pc, &g);
        func_08867A38(u, *a, *b, *c, *d, *e, *f, *g);
        break;
    case 41:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        s->pc = Script_ReadOperand(s, s->pc, &e);
        if (*e == 0) func_08867DA4(u, *a, *b, *c, *d, 0);
        else if (*e == 1 && u->f4) func_08867DA4(u->f4, *a, *b, *c, *d, 0);
        else if (*e == 2 && u->f8) func_08867DA4(u->f8, *a, *b, *c, *d, 0);
        break;
    case 170:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (*b == 0) {
            func_088432C4(u, *a);
        }
        else if (1 == *b && u->f4) func_088432C4(u->f4, *a);
        else if (*b == 2 && u->f8) func_088432C4(u->f8, *a);
        break;
    case 171:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        func_08867C94(u, *a, *b, *c, *d);
        break;
    case 42: {
        int x1 = Script_Arg(s, s->pc[1]);
        int x2 = Script_Arg(s, s->pc[2]);
        int x3 = Script_Arg(s, s->pc[3]);
        int x4 = Script_Arg(s, s->pc[4]);
        int x5 = Script_Arg(s, s->pc[5]);
        int x6 = Script_Arg(s, s->pc[6]);
        int x7 = Script_Arg(s, s->pc[7]);
        func_08865564(u, x1, x2, x3, x4, x5, x6, x7 != 0);
        s->pc += 8;
        break;
    }
    case 43:
        s->pc += 1;
        break;
    case 44:
        func_08867FA4(u, s->pc[1], F(2), s->pc[3], s->pc[4]);
        s->pc += 5;
        break;
    case 45:
        func_088681C0(u, F(1), s->pc[2], 0);
        s->pc += 3;
        break;
    case 46:
        func_0886827C(u, s->pc[1], F(2), s->pc[3], s->pc[4]);
        s->pc += 5;
        break;
    case 47:
        func_08868498(u, F(1), s->pc[2], 0);
        s->pc += 3;
        break;
    case 50:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        Actor_SetHands(u->f0, *a, *b, 0);
        break;
    case 51:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        Actor_ShowWeapon(u->f0, *a, *b);
        break;
    case 52:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_0880AFA0(u->f0, *a);
        break;
    case 53:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_0880B0E8(u->f0, *a);
        break;
    case 54:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        func_08868A08(u, *a, *b, *c, *d);
        break;
    case 55:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        func_08868CA0(u, *a, *b, *c, *d);
        break;
    case 56:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        func_08868F34(u, *a, *b, *c);
        break;
    case 57:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        int ol88719 = *a;
        func_08869190(u, ol88719, *b, *c);
        break;
    case 58:
        if (bt) s->res2 = func_0884DC28(bt);
        s->pc += 1;
        break;
    case 59:
        if (bt != 0) {
            int v = 0;
            bool neg;
            if (u->f14 < 2) {
                Side *sd = bt->sides;
                v = sd[u->f14].fD0;
            }
            v = v - 1;
            neg = v < 0;
            if (neg) v = 0;
            s->res2 = v % 3;
        } else {
            s->res2 = 0;
        }
        s->pc += 1;
        break;
    case 60:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        func_088668E8(u, *a, *b, *c, *d, 1);
        break;
    case 61:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        func_08866B28(u, *a, *b, 0, 1);
        break;
    case 62: {
        int x1 = Script_Arg(s, s->pc[1]);
        int x2 = Script_Arg(s, s->pc[2]);
        int x3 = Script_Arg(s, s->pc[3]);
        int x4 = Script_Arg(s, s->pc[4]);
        int x5 = Script_Arg(s, s->pc[5]);
        func_088693E8(u, x1, x2, x3, x4, x5);
        s->pc += 6;
        break;
    }
    case 63: {
        int x1 = Script_Arg(s, s->pc[1]);
        int x2 = Script_Arg(s, s->pc[2]);
        int x3 = Script_Arg(s, s->pc[3]);
        func_08869624(u, x1, x2, x3, 0);
        s->pc += 4;
        break;
    }
    case 64: {
        int x1 = Script_Arg(s, s->pc[1]);
        int x2 = Script_Arg(s, s->pc[2]);
        int x3 = Script_Arg(s, s->pc[3]);
        func_088697D8(u, x1, x2, x3);
        s->pc += 4;
        break;
    }
    case 65:
        func_088699D4(u, Script_Arg(s, s->pc[1]), 0);
        s->pc += 2;
        break;
    case 66: {
        int x1 = Script_Arg(s, s->pc[1]);
        int x2 = Script_Arg(s, s->pc[2]);
        int x3 = Script_Arg(s, s->pc[3]);
        int x4 = Script_Arg(s, s->pc[4]);
        int x5 = Script_Arg(s, s->pc[5]);
        int x6 = Script_Arg(s, s->pc[6]);
        func_08869D04(u, x1, x2, x3, x4, x5, x6);
        s->pc += 7;
        break;
    }
    case 67: {
        int x1 = Script_Arg(s, s->pc[1]);
        int x2 = Script_Arg(s, s->pc[2]);
        int x3 = Script_Arg(s, s->pc[3]);
        int x4 = Script_Arg(s, s->pc[4]);
        func_08869F48(u, x1, x2, x3, x4, 0);
        s->pc += 5;
        break;
    }
    case 68:
        func_088408E4(u);
        s->pc += 1;
        break;
    case 69:
        if (!func_08840AE0(u)) return 0;
        s->pc += 1;
        break;
    case 70:
        func_08840D88(u);
        s->pc += 1;
        break;
    case 71:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        func_0886A0B0(u, *a, *b, *c, *d);
        break;
    case 72:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        func_0886A2D0(u, *a, *b, 0);
        break;
    case 73:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        func_0886A3A0(u, *a, *c, *b, *d);
        break;
    case 74:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        func_0886A5C0(u, *b, *a, 0);
        break;
    case 75:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        func_0886A6D4(u, *a, *c, *b, *d);
        break;
    case 76:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        func_0886A8F4(u, *a, *b, 0);
        break;
    case 77:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        func_0886A950(u, *a, *b, *c);
        break;
    case 78:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_0886AB4C(u, *a, 0);
        break;
    case 79:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_08849554(u, *a, 0);
        break;
    case 80: {
        int x1 = Script_Arg(s, s->pc[1]);
        int x2 = Script_Arg(s, s->pc[2]);
        int x3 = Script_Arg(s, s->pc[3]);
        float f0;
        f0 = F(4);
        float f1 = F(5);
        float f2 = F(6);
        int x4 = Script_Arg(s, s->pc[7]);
        func_0886AB94(u, x1, x2, x3, x4, f0, f1, f2);
        s->pc += 8;
        break;
    }
    case 81: {
        int x1 = Script_Arg(s, s->pc[1]);
        int x2 = Script_Arg(s, s->pc[2]);
        func_0886AE1C(u, x1, x2, 0, F(3), F(4), F(5));
        s->pc += 6;
        break;
    }
    case 82:
        if (u->f1128->f7C->f8 != 0) return 0;
        s->pc += 1;
        break;
    case 83:
        s->res2 = func_08843B1C(u);
        s->pc += 1;
        break;
    case 84:
        func_08868540(u, s->pc[1], F(2), s->pc[3]);
        s->pc += 4;
        break;
    case 85:
        func_088687A4(u, s->pc[1], F(2), s->pc[3]);
        s->pc += 4;
        break;
    case 86:
        func_0886B664(u, s->pc[1], F(2), s->pc[3], 0);
        s->pc += 4;
        break;
    case 87:
        func_0886B424(u, s->pc[1], s->pc[2], F(3), s->pc[4], s->pc[5]);
        s->pc += 6;
        break;
    case 88:
        func_0886B900(u, s->pc[1], s->pc[2], s->pc[3], 0);
        s->pc += 4;
        break;
    case 89:
        func_0886B6C8(u, s->pc[1], s->pc[2], s->pc[3], s->pc[4], s->pc[5]);
        s->pc += 6;
        break;
    case 90:
        func_0886BB80(u, s->pc[1], s->pc[2], s->pc[3], s->pc[4], 0);
        s->pc += 5;
        break;
    case 91:
        func_0886B94C(u, s->pc[1], s->pc[2], s->pc[3], s->pc[4], s->pc[5], s->pc[6]);
        s->pc += 7;
        break;
    case 92:
        func_08867B60(u, s->pc[1], s->pc[2], s->pc[3], s->pc[4], F(5), F(6), F(7));
        s->pc += 8;
        break;
    case 93:
        func_08867E90(u, s->pc[1], s->pc[2], 0, F(3), F(4), F(5));
        s->pc += 6;
        break;
    case 94: {
        int x = s->pc[2];
        int k = s->pc[1];
        int *str = s->pc + 3;
        int act = 0;
        if (k == 0) act = u->f0;
        else if (k == 1 && u->f4) act = u->f4->f0;
        else if (k == 2 && u->f8) act = u->f8->f0;
        if (act != 0) Actor_ShowShape(act, str, x);
        s->pc += 2;
        {
            int *q = s->pc;
            int n = strlen(s->str + 4) + 1;
            s->pc = q + ((n + 3) & ~3) / 4;
        }
        s->pc += 1;
        break;
    }
    case 95: {
        int k = s->pc[1];
        int x = s->pc[2];
        int y = s->pc[3];
        Unit *t = 0;
        if (k == 0) t = u;
        else if (k == 1 && u->f4) t = u->f4;
        else if (k == 2 && u->f8) t = u->f8;
        if (t != 0) func_0884151C(t, x, y);
        s->pc += 4;
        break;
    }
    case 96: {
        int k = s->pc[1];
        s->pc++;
        Unit *t = 0;
        if (!k) t = u;
        else if (k == 1 && u->f4) t = u->f4;
        else if (k == 2 && u->f8) t = u->f8;
        int ok = 0;
        if (t && func_08841738(u)) ok = 1;
        if (!ok) return 0;
        s->pc++;
        break;
    }
    case 97:
        {
            int x = s->pc[1];
            int y = s->pc[2];
            void *g = D_08A27468;
            float value = F(3);
            if (g) func_0882DD54(g, x, y, value);
        }
        s->pc = s->pc + 4;
        break;
    case 98:
        if (D_08A27468) func_0882DDB0(D_08A27468);
        s->pc += 1;
        break;
    case 99: {
        int *p;
        int n;
        func_0886BC0C(u, s->pc[1], s->pc + 2, s->pc[3], s->pc[4]);
        p = s->pc;
        n = strlen((const char *)(p + 2)) + 1;
        s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + 4 * sizeof(int)));
        break;
    }
    case 150:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        {
            int pad[2];
            Rng r;
            s->res2 = r.next() % *a;
        }
        break;
    case 151:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        func_08846008(u, *a, *b);
        break;
    case 152:
        if (u->f0 != 0) {
            char *anm;
            anm = 0;
            anm = 0;
            anm = Chara_GetSlot(((Actor *)u->f0)->f14);
            if (anm) {
                char b1[64];
                char b2[64];
                memset(b1, 0, 0x40);
                sprintf(b1, D_08A1ED28, anm);
                memset(b2, 0, 0x40);
                sprintf(b2, D_08A1ED3C, anm);
                func_088411DC(u, b1, b2);
            }
        }
        s->pc = 2 + s->pc;
        break;
    case 153:
        func_08841408(u);
        s->pc += 1;
        break;
    case 154:
        {
            int x = s->pc[1];
            int y = s->pc[2];
            void *g = u->f10;
            if (g != 0) func_0883DD60(g, x, 0 == y);
        }
        s->pc = s->pc + 3;
        break;
    case 155:
        {
            void *g = u->f10;
            int f = s->pc[1];
            if (g) func_0883DE3C(g, f != 0);
        }
        s->pc = s->pc + 2;
        break;
    case 156: {
        int v = 0;
        if (u->f10 != 0) v = func_0883DDF8(u->f10);
        s->res2 = s->res = v != 0;
        s->pc += 1;
        break;
    }
    case 160:
        {
            int f = s->pc[1];
            void *g = u->f10;
            if (g) func_0883DE88(g, f != 0);
        }
        s->pc += 2;
        break;
    case 161:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->pc = Script_ReadOperand(s, s->pc, &d);
        func_0886BED8(u, *a, *b != 0, *c, *d);
        break;
    case 162:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        func_0886C0E0(u, *a != 0, *b, 0);
        break;
    }
    return s->pc;
}
