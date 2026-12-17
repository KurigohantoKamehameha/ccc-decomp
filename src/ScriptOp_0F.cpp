struct V3 { float x, y, z; } __attribute__((aligned(16)));
struct V2 { float x, y; } __attribute__((aligned(16)));
struct Script { char p0[8]; union { int *pc; char *str; }; };
struct Obj {
    char p0[9]; unsigned char f9; char pA[0x80 - 0xA]; void *f80; char p84[0x10C - 0x84]; float f10C; char p110[0x145 - 0x110]; bool f145; char p146[0x1C0 - 0x146]; unsigned char f1C0, f1C1, f1C2, f1C3;
    void SetF9(bool v) { f9 = v; }
    void SetF1C0(bool v) { f1C0 = v; }
    void SetF1C1(bool v) { f1C1 = v; }
    void SetF1C2(bool v) { f1C2 = v; }
    void SetF1C3(bool v) { f1C3 = v; }
};
extern "C" int *Script_ReadOpOperand(Script *s, int *pc, int **a);
extern "C" int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);
extern "C" unsigned int strlen(const char *s);
extern "C" void func_088FB1C4(Obj *o, int v);
extern "C" void func_088FBCA8(Obj *o);
extern "C" void func_08901714(Obj *o);
extern "C" void func_08902D40(int o, int *name, int a, int b, int c, V3 *p, V3 *q, V3 *r);
extern "C" void func_0890311C(int o, int *name, int a, int b, V2 *p, V2 *q, V2 *r, float x, float y, float z);
extern "C" void func_0890326C(int o, int *name, int a, int b, int c, int d, int e);
extern "C" void Model_ShowShape(Obj *o, int *name, bool on);
extern "C" float func_089078A0(void *p);
extern "C" void func_089032E8(Obj *o, int *name);
#define SKIP_STR(p) do { int *p_ = (p); int n_ = strlen(s->str) + 1; (p) = p_ + ((n_ + 3) & ~3) / 4; } while (0)
extern "C" int *ScriptOp_0F(Script *s)
{
    int *a;
    int *b;
    V3 v1, v2, v3;
    V2 u1, u2, u3;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        break;
    case 1:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_088FB1C4((Obj *)*a, 3);
        break;
    case 2:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_088FBCA8((Obj *)*a);
        break;
    case 3:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_08901714((Obj *)*a);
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
        func_08902D40(o, name, p[0], p[1], p[2], &v1, &v2, &v3);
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
        func_0890311C(o, name, p[0], p[1], &u1, &u2, &u3, ((float *)p)[8] * 0.017453292f, ((float *)p)[9] * 0.017453292f, ((float *)p)[10] * 0.017453292f);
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
        func_0890326C(o, name, p[0], p[1], p[2], p[3], p[4]);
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
        { Obj *o = (Obj *)*a; o->f145 = *b != 0; }
        break;
    case 13:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        Model_ShowShape((Obj *)*a, s->pc, *b != 0);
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
            if (fv < func_089078A0(o->f80)) o->f10C = fv;
            else o->f10C = func_089078A0(o->f80);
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
        func_089032E8((Obj *)*a, p);
        q = s->pc;
        n = strlen((const char *)p) + 1;
        s->pc = q + ((n + 3) & ~3) / 4;
        break;
    }
    }
    return s->pc;
}
