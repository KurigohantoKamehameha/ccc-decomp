struct Script { char p0[8]; union { int *pc; char *str; }; char pC[0x44 - 0xC]; char *base; char p48[0x70 - 0x48]; int res; int res2; char p78[0xE0 - 0x78]; };
struct __attribute__((aligned(16))) V3 { float x, y, z; };
struct GameState { int f0; unsigned int f4; int f8; };
struct Field { char p[0x80]; Script sub[2]; };
struct Sub { char p[0x1C0]; unsigned char b0, b1, b2, b3; void Set0(bool v) { b0 = v; } void Set1(bool v) { b1 = v; } void Set2(bool v) { b2 = v; } void Set3(bool v) { b3 = v; } };
struct Ent { unsigned int f0; char p4[0xC]; Sub sub; char rest[0x6C0 - 0x10 - 0x1C4]; };
struct Named { int f0; char name[1]; };
struct ObjList { Named **items; char p4[4]; void *f8; };
struct Copy4 { float a, b, c; int d; };
struct Shape { char p[0xC]; int fC; };
struct Actor { char p[0x2C]; int f2C; char p30[0x990 - 0x30]; char name[1]; };
struct Pos { char p[0x10]; float x, y, z; char p1C[4]; float f20, f24, f28; char p2C[4]; int f30; };
extern "C" GameState g_GameState;
extern "C" int *Script_ReadOpOperand(Script *s, int *pc, int **a);
extern "C" int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);
extern "C" int *Script_ReadOperand(Script *s, int *pc, int **a);
extern "C" unsigned int strlen(const char *s);
extern "C" int strcmp(const char *a, const char *b);
extern "C" void func_08968470(int a);
extern "C" void func_089681DC(void);
extern "C" void func_089685D0(int a, int b);
extern "C" void func_0895BAF0(char *p);
extern "C" void func_0895BB6C(char *p);
extern "C" int func_089681BC(void);
extern "C" int func_0895BB08(void);
extern "C" void func_0895BB84(void);
extern "C" void func_08961920(V3 *p);
extern "C" void func_089684E8(unsigned char a, int b);
extern "C" void func_08968558(Script *s);
extern "C" void func_08968390(char *p);
extern "C" void func_0895BB2C(int a);
extern "C" int func_0895BB38(void);
extern "C" void func_089683C0(char *p);
extern "C" void func_08961DAC(int a, int *pc, unsigned char b);
extern "C" void func_08961AF0(int a, int b);
extern "C" void *func_08961778(void);
extern "C" void *func_088F5B60(void *a, int b);
extern "C" void *func_089617B4(void);
extern "C" int func_08918F5C(void *a, void *b, void *c);
extern "C" void func_08961B78(char *p);
extern "C" int func_08961E00(int a);
extern "C" Actor *Actor_FindByKind(int k);
extern "C" Actor *Actor_FindByName(int *name);
extern "C" void func_089253A8(Actor *a, Actor *b, int c, int d, int e, int f, float g);
extern "C" void Actor_GetPos(Actor *a, V3 *p);
extern "C" void func_08965D04(int a);
extern "C" void func_08965D3C(int *pc, int a, int b, int c);
extern "C" Field *Field_Get(void);
extern "C" void func_08965D58(int *pc, int a, int b);
extern "C" void *func_08965E10(int i);
extern "C" void func_088DE38C(void *a, int b, int c);
extern "C" Pos *func_08961B3C(void);
extern "C" Ent *func_089617F0(void);
extern "C" Copy4 *func_088F5CA0(void *a, int b);
extern "C" Shape *func_088DB374(Copy4 *a);
extern "C" void func_089685F4(int a);
extern "C" void func_089681F8(void);
extern "C" int func_0896A0E4(Script *s, int a);
extern "C" ObjList *func_0896182C(void);
extern "C" int func_088F5A40(void *a);
extern "C" void func_088DE3F0(Named *o, int a, int b, int c, int d, int e, float f);
extern "C" int func_08965E04(void);
extern "C" void func_08965D7C(int i, int a, int b, int c, int d, int e, float f);
extern "C" void func_08965D60(int i, int a);
extern "C" void func_0893CB94(char *p);
extern "C" void func_08961E80(int a, int *name, int b, int c, int d, int e, float f);
extern "C" void func_08961CDC(int a, int b, float c, float d);
extern "C" int ObjFile_FindDataByName(int *pc, int a, int b);
extern "C" int TexBank_Load(int *name, int a, int b);
extern "C" int func_0895BCFC(int a, int *pc);
extern "C" int func_08969FAC(Script *s, int a);
extern "C" void func_08959F20(char *p, int a, int b);
extern "C" int Dialog_StopScript(void);
extern "C" int Dialog_GetYesNoResult(void);
extern "C" void func_08959FC8(char *p);
extern "C" void func_089686AC(char *p);
extern "C" void func_08824074(void);
extern "C" void func_08824088(void);
extern "C" int func_0896A010(int a, int b, int c);
extern "C" void func_08959F74(char *p, int a, int b);
extern "C" void func_08966CB4(int a, int b, int c, int d);
extern "C" void func_08966FAC(int a);
extern "C" int func_08968928(void);
extern "C" void func_08968230(void);
extern "C" void func_0895A038(char *a, char *b);
extern "C" void func_0895A0C0(char *a, int b);
extern "C" void func_0895A108(char *a, char *b, int c);
extern "C" void func_0895A000(char *p);
extern "C" void func_0895A07C(char *a, char *b);
#define SKIPAT(o) do { int *p_ = s->pc; int n_ = strlen((const char *)(p_ + (o))) + 1; s->pc = (int *)((char *)p_ + ((((n_ + 3) & ~3) / 4) * sizeof(int) + (o) * sizeof(int))); } while (0)
extern "C" int *ScriptOp_FieldScene(Script *s)
{
    int *a;
    int *b;
    int *c;
    int r;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (!(g_GameState.f4 & 0x280000)) func_08968470(*a);
        break;
    case 1:
        func_089681DC();
        s->pc += 1;
        break;
    case 2:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        func_089685D0(*a, *b);
        break;
    case 3:
        {
            int off = s->pc[1];
            func_0895BAF0(s->base + off);
        }
        s->pc += 2;
        break;
    case 4:
        {
            int off = s->pc[1];
            func_0895BB6C(s->base + off);
        }
        s->pc += 2;
        break;
    case 5:
        {
            int *p;
            int n;
            s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
            s->pc = Script_ReadOperand(s, s->pc, &c);
            p = s->pc;
            n = strlen(s->str) + 1;
            s->pc = p + ((n + 3) & ~3) / 4;
        }
        break;
    case 6:
        s->res2 = func_089681BC() ? (s->res = func_0895BB08()) : (s->res = -1);
        s->pc += 1;
        break;
    case 7:
        if (func_089681BC()) func_0895BB84();
        s->pc += 1;
        break;
    case 8: {
        V3 v;
        v.x = ((float *)s->pc)[1];
        v.y = ((float *)s->pc)[2];
        v.z = ((float *)s->pc)[3];
        func_08961920(&v);
        s->pc += 4;
        break;
    }
    case 9:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_089684E8(*a != 0, 1);
        break;
    case 10:
        func_08968558(s);
        s->pc += 1;
        break;
    case 11:
        {
            int off = s->pc[1];
            func_08968390(s->base + off);
        }
        s->pc += 2;
        break;
    case 12:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        if (func_089681BC()) func_0895BB2C(*a);
        break;
    case 13:
        s->res2 = func_089681BC() ? (s->res = func_0895BB38()) : (s->res = 0);
        s->pc += 1;
        break;
    case 14:
        {
            int off = s->pc[1];
            func_089683C0(s->base + off);
        }
        s->pc += 2;
        break;
    case 15:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        func_08961DAC(*a, s->pc, *b != 0);
        SKIPAT(0);
        break;
    case 16:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (func_089681BC()) func_08961AF0(*a, *b);
        break;
    case 17:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 18:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 19: {
        void *p1, *p2;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        p1 = func_088F5B60(func_08961778(), *a);
        p2 = func_088F5B60(func_08961778(), *b);
        if (p1 && p2) {
            r = func_08918F5C(func_089617B4(), p1, p2);
            s->res = r;
            s->res2 = r;
        }
        break;
    }
    case 20:
        {
            int off = s->pc[1];
            func_08961B78(s->base + off);
        }
        s->pc += 2;
        break;
    case 21:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_08961E00(*a);
        s->res = r;
        s->res2 = r;
        break;
    case 22: {
        int k = s->pc[1];
        int x = s->pc[2];
        float w = ((float *)s->pc)[3];
        int y = s->pc[4];
        int z = s->pc[5];
        s->pc += 6;
        func_089253A8(Actor_FindByKind(0), Actor_FindByKind(k), x, 1, y, z, w);
        return 0;
    }
    case 25: {
        Actor *ac;
        V3 pos;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        ac = Actor_FindByKind(*a);
        if (ac) {
            Actor_GetPos(ac, &pos);
            func_08961920(&pos);
        }
        break;
    }
    case 26:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_08965D04(*a);
        break;
    case 27:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        func_08965D3C(s->pc, *a, *b, *c);
        SKIPAT(0);
        break;
    case 28: {
        Field *f;
        s->res = 0;
        s->res2 = 0;
        f = Field_Get();
        if (f) {
            Script *sc = &f->sub[1];
            if (sc) {
                switch (sc->res) {
                case 0:
                    s->res = 1;
                    s->res2 = 1;
                    break;
                case 1:
                    s->res = 0;
                    s->res2 = 0;
                    break;
                case 2:
                    s->res = -1;
                    s->res2 = -1;
                    break;
                }
            }
        }
        s->pc += 1;
        break;
    }
    case 29:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        func_08965D58(s->pc, *a, *b);
        SKIPAT(0);
        break;
    case 30:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        func_088DE38C(func_08965E10(*a), *b, *c);
        break;
    case 31: {
        Pos *p = func_08961B3C();
        if (p) {
            p->x = ((float *)s->pc)[1];
            p->y = ((float *)s->pc)[2];
            p->z = ((float *)s->pc)[3];
        }
        s->pc += 4;
        break;
    }
    case 32: {
        int *p = (int *)func_08961B3C();
        if (p) p[12] = s->pc[1];
        s->pc += 2;
        break;
    }
    case 33: {
        int *p = (int *)func_08961B3C();
        if (p) p[1] = s->pc[1];
        s->pc += 2;
        break;
    }
    case 34: {
        Pos *p = func_08961B3C();
        if (p) {
            p->f20 = ((float *)s->pc)[1];
            p->f24 = ((float *)s->pc)[2];
            p->f28 = ((float *)s->pc)[3];
        }
        s->pc += 4;
        break;
    }
    case 35: {
        Ent *e;
        int i;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        e = func_089617F0();
        if (e) {
            for (i = 0; i < 2; i++) {
                if (e[i].f0 & 1) e[i].sub.Set0(*a != 0);
            }
        }
        break;
    }
    case 36: {
        Ent *e;
        int i;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        e = func_089617F0();
        for (i = 0; i < 2; i++) {
            if (e[i].f0 & 1) e[i].sub.Set1(*a != 0);
        }
        break;
    }
    case 37: {
        Ent *e;
        int i;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        e = func_089617F0();
        for (i = 0; i < 2; i++) {
            if (e[i].f0 & 1) e[i].sub.Set2(*a != 0);
        }
        break;
    }
    case 38: {
        Ent *e;
        int i;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        e = func_089617F0();
        for (i = 0; i < 2; i++) {
            if (e[i].f0 & 1) e[i].sub.Set3(*a != 0);
        }
        break;
    }
    case 39: {
        void *l;
        Copy4 *d, *src;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        l = func_08961778();
        d = func_088F5CA0(l, *a);
        if (d && (src = (Copy4 *)func_088F5B60(l, *b)) != 0) {
            Shape *sh;
            *d = *src;
            sh = func_088DB374(d);
            if (sh) sh->fC = 0;
        }
        break;
    }
    case 40:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 41:
        func_089685F4(g_GameState.f8);
        s->pc += 1;
        break;
    case 42:
        func_089681F8();
        s->pc += 1;
        break;
    case 43:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        break;
    case 44:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_0896A0E4(s, *a);
        s->res = r;
        s->res2 = r;
        break;
    case 45: {
        int x = s->pc[1];
        float w = ((float *)s->pc)[2];
        int y = s->pc[3];
        int z = s->pc[4];
        int *name = s->pc + 5;
        Actor *p0;
        s->pc = name;
        p0 = Actor_FindByKind(0);
        func_089253A8(p0, Actor_FindByName(name), x, 1, y, z, w);
        {
            int *p = s->pc;
            int n = strlen((const char *)name) + 1;
            s->pc = p + ((n + 3) & ~3) / 4;
        }
        return 0;
    }
    case 46: {
        int i;
        if (func_0896182C()) {
            int n = func_088F5A40(func_0896182C()->f8);
            Named **lst = func_0896182C()->items;
            int j;
            for (j = 0; j < n; j++) {
                if (lst[j] && lst[j]->f0 && strcmp(lst[j]->name, (const char *)(s->pc + 7)) == 0) {
                    int *p = s->pc;
                    func_088DE3F0(lst[j], p[1], p[2], p[3], p[4], p[5], ((float *)p)[6]);
                    break;
                }
            }
        }
        for (i = 0; i < func_08965E04(); i++) {
            char *e = (char *)func_08965E10(i);
            if (e && strcmp(e + 4, (const char *)(s->pc + 7)) == 0) {
                int *p = s->pc;
                func_08965D7C(i, p[1], p[2], p[3], p[4], p[5], ((float *)p)[6]);
                break;
            }
        }
        {
            int n_;
            s->pc = (int *)((char *)s->pc + (((((n_ = strlen(s->str + 0x1C) + 1) + 3) & ~3) / 4) * sizeof(int) + 7 * sizeof(int)));
        }
        break;
    }
    case 47: {
        int i;
        for (i = 0; i < func_08965E04(); i++) {
            char *e = (char *)func_08965E10(i);
            if (e && strcmp(e + 4, (const char *)(s->pc + 2)) == 0) func_08965D60(i, s->pc[1]);
        }
        SKIPAT(2);
        break;
    }
    case 48:
        {
            int off = s->pc[1];
            func_0893CB94(s->base + off);
        }
        s->pc += 2;
        break;
    case 49: {
        Actor *ac = Actor_FindByKind(0);
        s->res = 0;
        s->res2 = 0;
        if (ac && g_GameState.f0 == 0 && (ac->f2C == 1 || ac->f2C == 2)) {
            s->res = 1;
            s->res2 = 1;
        }
        s->pc += 1;
        break;
    }
    case 50:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        break;
    case 51:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 52: {
        int *p = Script_ReadOpOperand(s, s->pc, &a);
        s->pc = p;
        func_08961E80(*a, p + 5, p[0], p[1], p[2], p[3], ((float *)p)[4]);
        SKIPAT(5);
        break;
    }
    case 54: {
        float *fx, *fy;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, (int **)&fx);
        s->pc = Script_ReadOperand(s, s->pc, (int **)&fy);
        s->pc = Script_ReadOperand(s, s->pc, &b);
        {
            int i = *a;
            float x = *fx;
            float y = *fy;
            func_08961CDC(i, *b, x, y);
        }
        break;
    }
    case 55:
        s->pc += 1;
        break;
    case 56:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        break;
    case 57:
        s->pc += 2;
        break;
    case 58:
        {
            int *p;
            int n;
            s->pc = Script_ReadOpOperand(s, s->pc, &a);
            if (ObjFile_FindDataByName(s->pc, 0, 0) || (g_GameState.f4 & 0x40)) TexBank_Load(s->pc, *a, 0);
            p = s->pc;
            n = strlen(s->str) + 1;
            s->pc = p + ((n + 3) & ~3) / 4;
        }
        break;
    case 59: {
        int *p = s->pc;
        int n = strlen(s->str + 4) + 1;
        s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        break;
    }
    case 60:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_0895BCFC(*a, s->pc);
        s->res = r;
        s->res2 = r;
        SKIPAT(0);
        break;
    case 61:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 62:
        s->pc += 1;
        break;
    case 63: {
        int *p = s->pc;
        int n = strlen(s->str + 4) + 1;
        s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        break;
    }
    case 64:
        s->pc += 1;
        break;
    case 65:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_08969FAC(s, *a);
        s->res = r;
        s->res2 = r;
        break;
    case 80:
        {
            int off = s->pc[1];
            func_08959F20(s->base + off, 1, 2);
        }
        s->pc += 2;
        break;
    case 81:
        if (!Dialog_StopScript()) {
            g_GameState.f4 &= ~0x100000;
            s->pc += 1;
        }
        return 0;
    case 82:
        r = Dialog_GetYesNoResult();
        s->res = r;
        s->res2 = r;
        s->pc += 1;
        break;
    case 83:
        {
            int off = s->pc[1];
            func_08959FC8(s->base + off);
        }
        s->pc += 2;
        break;
    case 84:
        {
            int off = s->pc[1];
            func_089686AC(s->base + off);
        }
        s->pc += 2;
        break;
    case 85:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        break;
    case 86:
        func_08824074();
        func_08824088();
        s->pc += 1;
        break;
    case 87: {
        Actor *a1, *a2;
        int v;
        int *name = s->pc + 1;
        a1 = Actor_FindByName(name);
        {
            int *p = s->pc;
            int n = strlen((const char *)name) + 1;
            s->pc = (int *)((char *)p + ((((n + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        }
        name = s->pc;
        a2 = Actor_FindByName(name);
        {
            int *p = s->pc;
            int n = strlen((const char *)name) + 1;
            s->pc = p + ((n + 3) & ~3) / 4;
        }
        v = s->pc[1];
        s->pc += 1;
        func_089253A8(a1, a2, 0, 1, 3, v, 0.0f);
        return 0;
    }
    case 88:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        s->res2 = func_0896A010(*a, *b, *c);
        break;
    case 89:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        {
            int off = *a;
            func_08959F74(s->base + off, 1, 2);
        }
        break;
    case 90:
        func_08966CB4(-1, 0x70, 0, 0);
        func_08966FAC(0x6E);
        s->pc += 1;
        break;
    case 91: {
        Actor *ac = Actor_FindByKind(func_08968928());
        s->res = 0;
        s->res2 = 0;
        if (ac) {
            if (strcmp(ac->name, (const char *)(s->pc + 1)) == 0) {
                s->res = 1;
                s->res2 = 1;
            }
        }
        int n;
        s->pc = (int *)((char *)s->pc + (((((n = strlen(s->str + 4) + 1) + 3) & ~3) / 4) * sizeof(int) + sizeof(int)));
        break;
    }
    case 92:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc += 1;
        break;
    case 93:
        func_08968230();
        break;
    case 94:
        {
            int off = s->pc[1];
            func_0895A038(s->base + off, 0);
        }
        s->pc += 2;
        break;
    case 95:
        {
            int o1 = s->pc[1];
            func_0895A038(s->base + o1, s->base + s->pc[2]);
        }
        s->pc += 3;
        break;
    case 96:
        {
            int off = s->pc[1];
            func_0895A0C0(s->base + off, 1);
        }
        s->pc += 2;
        break;
    case 97:
        {
            int o1 = s->pc[1];
            func_0895A108(s->base + o1, s->base + s->pc[2], 1);
        }
        s->pc += 3;
        break;
    case 98:
        {
            int off = s->pc[1];
            func_0895A000(s->base + off);
        }
        s->pc += 2;
        break;
    case 99:
        {
            int off = s->pc[1];
            func_0895A07C(s->base + off, 0);
        }
        s->pc += 2;
        break;
    case 100:
        {
            int o1 = s->pc[1];
            func_0895A07C(s->base + o1, s->base + s->pc[2]);
        }
        s->pc += 3;
        break;
    }
    return s->pc;
}
