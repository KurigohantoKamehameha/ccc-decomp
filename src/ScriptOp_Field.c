typedef struct Script { char p0[8]; int *pc; char pC[0x44 - 0xC]; char *base; char p48[0x70 - 0x48]; int res; int res2; char p78[0xE0 - 0x78]; } Script;
typedef struct { int f0; unsigned int f4; char p8[0x18 - 8]; int f18; int f1C; } GameState;
typedef struct { char p[0xC]; int fC; char p10[0x1C - 0x10]; unsigned int f1C; char p20[0x88 - 0x20]; int f88; } FieldCfg;
typedef struct { char p[0x48]; unsigned int f48; char p4C[0x70 - 0x4C]; int f70; char p74[0x80 - 0x74]; Script sub; char p160[0x1F1 - 0x160]; unsigned char f1F1; char p1F2[2]; int f1F4; int f1F8; int f1FC; } Field;
typedef struct { char p[0x1B4]; int f1B4; int f1B8; int *f1BC; } BgField;
typedef struct { char p[0xC]; float fC; } Obj;
extern GameState g_GameState;
extern FieldCfg D_08B5D290;
extern void *g_Sound;
int *Script_ReadOpOperand(Script *s, int *pc, int **a);
int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);
int *Script_ReadOperand(Script *s, int *pc, int **a);
unsigned int strlen(const char *s);
void Script_PrepareSub(Script *s, int a);
int *Script_RunAt(Script *s, int *pc);
Field *Field_Get(void);
BgField *BgField_Get(void);
void *Actor_FindByKind(int k);
void *Actor_FindByName(int *name);
void func_08968470(int a);
void func_089685D0(int a, int b);
void *func_08957470(void);
void func_0895748C(void *a);
void func_089619D4(int a);
void func_0882BB00(void *a);
void func_08967AF0(Field *f);
void func_08965C08(int a);
void func_08965CB0(void);
int func_088DFB5C(int *name, int a, int b, int c, float f);
void func_08965C24(int a, int b);
int func_088F5D04(int *name, int a);
void func_08965C5C(int a, int b);
char *func_08965C40(int a);
void func_088E3C8C(char *p);
void func_088E3D3C(char *p);
void func_088E3D6C(char *p);
Obj *func_0895B194(void *a, int b, int c, int d, float f);
void func_08961E38(int a, float f);
void func_0896A6F4(void);
void func_0896A6BC(void);
int func_08806AF4(int a);
int func_08912CCC(void *s, int a);
void func_08961F18(unsigned char a);
void func_08961F50(int a, unsigned char b);
void func_08961F94(unsigned char a);
void func_08961FCC(int a, unsigned char b);
void func_08962010(int a, int b);
void func_08962054(int a, int b, int c);
void func_089682AC(int a);
int Field_HasFlag(int a);
void func_0895FE58(BgField *b, int a);
void func_0895FEB0(BgField *b, int a);
void func_0895FF08(BgField *b, int a, int *name);
void func_0895FFE4(BgField *b, int a, int *name);
void func_0896A768(void);
void func_0896A7FC(void);
void func_0896A864(int a);
void func_08960148(BgField *b, int a);
void func_089601E4(BgField *b, int a);
void func_08967D0C(Field *f);
void func_089601F4(BgField *b, unsigned char a);
void func_089602C0(BgField *b, int a);
void func_0896026C(BgField *b, int a);
void func_08968314(int a);
void *func_089566C4(int a, int b);
void func_0895B1CC(void *a);
void func_0896B418(int a);
void func_08961538(void);
void func_089614A0(void);
int func_08961608(void);
void func_0896144C(int a, int b, int c);
int func_089614D0(void);
void func_08961500(int a);
void func_08968954(void);
int func_089689B4(void);
int func_089689F4(void);
unsigned char func_0896B468(void);
void func_08968A34(unsigned char a);
int func_08968A68(void);
void func_08968984(void);
void func_089601EC(BgField *b, int a);
unsigned char func_0896B53C(void);
void Flag_Set(int a, int b);
#define SKIP() do { int *p_ = s->pc; int n_ = strlen((const char *)p_) + 1; s->pc = p_ + ((n_ + 3) & ~3) / 4; } while (0)
int *ScriptOp_Field(Script *s)
{
    int *a;
    int *b;
    int r;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_08968470(*a);
        break;
    case 1:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        func_089685D0(*a, *b);
        break;
    case 2:
        r = g_GameState.f1C;
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 3:
        func_08968470(g_GameState.f18);
        s->pc += 1;
        break;
    case 4:
        func_0895748C(func_08957470());
        s->pc += 2;
        break;
    case 5:
        if (D_08B5D290.fC) func_089619D4(D_08B5D290.fC);
        s->pc = s->pc + 1;
        break;
    case 6: {
        void *o = Actor_FindByKind(0);
        if (o) func_0882BB00(o);
        s->pc += 1;
        break;
    }
    case 7: {
        Field *f = Field_Get();
        if (f) func_08967AF0(f);
        s->pc += 1;
        break;
    }
    case 8:
        func_08965C08(s->pc[2]);
        s->pc += 3;
        break;
    case 9:
        func_08965CB0();
        s->pc += 1;
        break;
    case 10: {
        int x = s->pc[4];
        int y = s->pc[2];
        int z = s->pc[6];
        s->pc += 7;
        func_08965C24(func_088DFB5C(s->pc, y, (short)x, 0, 1.0f), z);
        SKIP();
        break;
    }
    case 11: {
        int y = s->pc[2];
        s->pc += 3;
        func_08965C5C(func_088F5D04(s->pc, 0), y);
        SKIP();
        break;
    }
    case 12:
        break;
    case 13: {
        char *o = func_08965C40(s->pc[2]);
        if (o) func_088E3C8C(o + 0x70);
        s->pc += 3;
        break;
    }
    case 14: {
        char *o = func_08965C40(s->pc[2]);
        if (o) func_088E3D3C(o + 0x70);
        s->pc += 3;
        break;
    }
    case 15: {
        char *o = func_08965C40(s->pc[2]);
        if (o) func_088E3D6C(o + 0x70);
        s->pc += 3;
        break;
    }
    case 16: {
        int x = s->pc[2];
        int y = s->pc[4];
        int z = s->pc[6];
        void *act;
        Obj *o;
        s->pc += 7;
        act = Actor_FindByName(s->pc);
        o = 0;
        if (act) o = func_0895B194(act, x, y, z, -1.0f);
        if (o && (D_08B5D290.f1C & 0x20)) o->fC = (float)D_08B5D290.f88;
        D_08B5D290.f88 = 0;
        D_08B5D290.f1C &= ~0x20;
        SKIP();
        break;
    }
    case 17:
        func_08961E38(s->pc[2], ((float *)s->pc)[4]);
        s->pc += 5;
        break;
    case 18:
        func_0896A6F4();
        s->pc += 1;
        break;
    case 19:
        func_0896A6BC();
        s->pc += 1;
        break;
    case 20:
        s->pc += 1;
        break;
    case 21:
        s->pc += 1;
        break;
    case 22:
        {
            int off = s->pc[2];
            int id = func_08806AF4(*(int *)(s->base + off));
            if (func_08912CCC(g_Sound, id)) return 0;
        }
        s->pc += 3;
        break;
    case 23:
        {
            int off = s->pc[2];
            int id = func_08806AF4(*(int *)(s->base + off));
            if (!func_08912CCC(g_Sound, id)) return 0;
        }
        s->pc += 3;
        break;
    case 24:
        func_08961F18(s->pc[2] != 0);
        s->pc += 3;
        break;
    case 25:
        func_08961F50(s->pc[2], s->pc[4] != 0);
        s->pc += 5;
        break;
    case 26:
        func_08961F94(s->pc[2] != 0);
        s->pc += 3;
        break;
    case 27:
        func_08961FCC(s->pc[2], s->pc[4] != 0);
        s->pc += 5;
        break;
    case 28:
        func_08962010(s->pc[2], s->pc[4]);
        s->pc += 5;
        break;
    case 29:
        func_08962054(s->pc[2], s->pc[4], s->pc[6]);
        s->pc += 7;
        break;
    case 30:
        func_089682AC(1);
        s->pc += 1;
        break;
    case 31:
        r = Field_HasFlag(1);
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 32: {
        int v = s->pc[2];
        int w = s->pc[4];
        BgField *bg = BgField_Get();
        if (bg) {
            if (w) func_0895FEB0(bg, v);
            else func_0895FE58(bg, v);
        }
        s->pc += 5;
        break;
    }
    case 33: {
        int v = s->pc[2];
        int *name;
        BgField *bg;
        s->pc += 3;
        name = s->pc;
        if (name && (bg = BgField_Get()) != 0) func_0895FF08(bg, v, name);
        SKIP();
        break;
    }
    case 34: {
        int v = s->pc[2];
        int *name;
        BgField *bg;
        s->pc += 3;
        name = s->pc;
        if (name && (bg = BgField_Get()) != 0) func_0895FFE4(bg, v, name);
        SKIP();
        break;
    }
    case 35:
        func_0896A768();
        s->pc += 1;
        break;
    case 36:
        func_0896A7FC();
        s->pc += 1;
        break;
    case 37:
        func_0896A864(0);
        s->pc += 1;
        break;
    case 38: {
        int v = s->pc[1];
        if (BgField_Get()) func_08960148(BgField_Get(), v);
        s->pc += 2;
        break;
    }
    case 39: {
        Field *f = Field_Get();
        if (f) {
            r = f->f1F1;
            s->res = r;
            s->res2 = r;
        }
        s->pc += 1;
        break;
    }
    case 40: {
        int v = s->pc[1];
        BgField *bg = BgField_Get();
        if (bg) func_089601E4(bg, v);
        s->pc += 2;
        break;
    }
    case 41: {
        Field *f = Field_Get();
        BgField *bg = BgField_Get();
        if (f && bg) {
            Script *sc = &f->sub;
            if (sc) {
                int id = bg->f1B4;
                if (id != -1) {
                    bg->f1BC = sc->pc;
                    Script_PrepareSub(sc, id);
                    sc->pc = Script_RunAt(sc, sc->pc);
                }
            }
        }
        s->pc += 1;
        break;
    }
    case 42: {
        Field *f = Field_Get();
        if (f) func_08967D0C(f);
        s->pc += 1;
        break;
    }
    case 43: {
        int v = s->pc[1];
        BgField *bg = BgField_Get();
        if (bg) func_089601F4(bg, v != 0);
        s->pc += 2;
        break;
    }
    case 44: {
        int v = s->pc[1];
        Field *f = Field_Get();
        if (f) {
            if (v) f->f48 |= 0x4000000;
            else *(unsigned int *)((char *)f + 0x48) = f->f48 & ~0x4000000;
        }
        s->pc += 2;
        break;
    }
    case 45: {
        int v = s->pc[1];
        BgField *bg = BgField_Get();
        if (bg) {
            if (v) func_0896026C(bg, 0);
            else func_089602C0(bg, 0);
        }
        s->pc += 2;
        break;
    }
    case 46: {
        int v = s->pc[1];
        if (BgField_Get()) {
            if (v == 0) func_08968314(0x8000000);
            else func_089682AC(0x8000000);
        }
        s->pc += 2;
        break;
    }
    case 47: {
        int v = s->pc[1];
        if (BgField_Get()) {
            if (v == 0) func_08968314(0x10000000);
            else func_089682AC(0x10000000);
        }
        s->pc += 2;
        break;
    }
    case 48:
        func_0895B1CC(func_089566C4(0x22C300B, 1));
        s->pc += 1;
        break;
    case 49:
        func_0896B418(g_GameState.f1C);
        s->pc += 1;
        break;
    case 50: {
        Field *f;
        int *p1;
        int *p2;
        int *p3;
        int *p4;
        int *p5;
        s->pc = Script_ReadOpOperands2(s, s->pc, &p1, &p2);
        s->pc = Script_ReadOperand(s, s->pc, &p3);
        s->pc = Script_ReadOperand(s, s->pc, &p4);
        s->pc = Script_ReadOperand(s, s->pc, &p5);
        func_089685D0(*p1, *p2);
        f = Field_Get();
        if (f) {
            f->f1F4 = *p4;
            f->f1F8 = *p5;
            f->f1FC = *p3;
        }
        break;
    }
    case 51:
        func_08961538();
        func_089614A0();
        func_0896144C(func_08961608(), -1, -1);
        s->pc += 1;
        break;
    case 52:
        if (!func_089614D0()) return 0;
        func_08961500(func_08961608());
        s->pc += 1;
        break;
    case 53:
        func_08968954();
        s->pc += 1;
        break;
    case 54:
        if (!func_089689B4()) return 0;
        s->pc += 1;
        break;
    case 55:
        if (!func_089689F4()) return 0;
        s->pc += 1;
        break;
    case 56:
        s->res2 = func_0896B468() ? (s->res = 1) : (s->res = 0);
        s->pc += 1;
        break;
    case 57:
        if (s->pc[1] == 0) func_08968A34(0);
        else func_08968A34(1);
        s->pc += 2;
        break;
    case 58:
        s->res2 = func_08968A68() ? (s->res = 1) : (s->res = 0);
        s->pc += 1;
        break;
    case 59:
        func_08968984();
        s->pc += 1;
        break;
    case 60: {
        Field *f = Field_Get();
        if (f) f->f70 = s->pc[1];
        s->pc += 2;
        break;
    }
    case 61: {
        BgField *bg = BgField_Get();
        if (bg) func_089601EC(bg, s->pc[1]);
        s->pc += 2;
        break;
    }
    case 62: {
        Field *f = Field_Get();
        BgField *bg = BgField_Get();
        if (f && bg) {
            Script *sc = &f->sub;
            if (sc) {
                int id = bg->f1B8;
                if (id != -1) {
                    bg->f1BC = sc->pc;
                    Script_PrepareSub(sc, id);
                    Script_RunAt(sc, sc->pc);
                }
            }
        }
        s->pc += 1;
        break;
    }
    case 63: {
        Field *f = Field_Get();
        Script *sc;
        if (f && (sc = &f->sub) != 0) {
            BgField *bg;
            if (sc->pc) {
                s->res = 0;
                s->res2 = 0;
                return 0;
            }
            bg = BgField_Get();
            if (bg) sc->pc = bg->f1BC;
            s->res = 1;
            s->res2 = 1;
            s->pc += 1;
        }
        break;
    }
    case 64:
        s->res2 = func_0896B53C() ? (s->res = 1) : (s->res = 0);
        s->pc += 1;
        break;
    case 65:
        Flag_Set(0xB6, 0);
        s->pc += 1;
        break;
    case 66:
        Flag_Set(0xB6, 1);
        s->pc += 1;
        break;
    case 67:
        Flag_Set(0x11DA, 1);
        s->pc += 1;
        break;
    case 68:
        Flag_Set(0x11DA, 0);
        s->pc += 1;
        break;
    case 69: {
        int x = s->pc[2];
        int y = s->pc[4];
        int z = s->pc[6];
        float fv = ((float *)s->pc)[8];
        void *act;
        s->pc += 9;
        act = Actor_FindByName(s->pc);
        if (act) func_0895B194(act, x, y, z, fv);
        SKIP();
        break;
    }
    }
    return s->pc;
}
