typedef struct { float x, y, z; } __attribute__((aligned(16))) V3;
typedef struct LRow { unsigned int f0; char p4[0x30 - 4]; int f30; char tail[480 - 0x34]; } LRow;
typedef struct Layout { char p[0x88]; LRow *rows; } Layout;
typedef struct { char p0[0x1C]; Layout *layout; int f20; int f24; char tail[480 - 0x28]; } Row;
typedef struct { char p[0x88]; Row *rows; } Ctx;
typedef struct Script { char p0[8]; int *pc; char pC[0xD4 - 0xC]; Ctx *ctx; } Script;
typedef struct { char p[0x10]; char *names; } Names;
typedef struct { char p[0x8C]; Names *f8C; } Field;
extern Field D_08B5D290;
int Script_Arg(Script *s, int a);
unsigned int strlen(const char *s);
char *strcpy(char *d, const char *s);
void *memset(void *p, int c, unsigned int n);
void *Mem_NewArray(unsigned int n);
void LayoutRes_Load(int *name, int a, int b);
void LayoutRes_Unload(int a);
Layout *LayoutRes_Get(int a, int b);
void func_088E4838(int a, Layout *l);
void Mob_SetFrame(Layout *l, int a);
void func_088E4C00(Layout *l, int a);
void func_088E4E24(Layout *l, V3 *v);
void func_088E4ED8(Layout *l, int a, int b, int c);
void Mob_SetPartFrame(Layout *l, int a, int b);
void func_088E4B74(Layout *l, int a);
void func_088E4BB8(Layout *l, int a);
int *ScriptOp_ExtData(Script *s)
{
    int *pc;
    V3 v;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int n;
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        LayoutRes_Load(s->pc + 3, a, b);
        pc = s->pc;
        n = strlen((const char *)(pc + 3)) + 1;
        pc += ((n + 3) & ~3) / 4 + 3;
        s->pc = pc;
        break;
    }
    case 1:
        LayoutRes_Unload(Script_Arg(s, s->pc[1]));
        s->pc += 2;
        break;
    case 2: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        s->ctx->rows[i].f20 = 10;
        s->ctx->rows[i].layout = LayoutRes_Get(a, b);
        s->ctx->rows[i].f24 = 0;
        if (a == 0x34 || a == 0x35) s->ctx->rows[i].f20 = 0x1D;
        s->pc += 4;
        break;
    }
    case 3: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        Layout *l = s->ctx->rows[i].layout;
        if (l) func_088E4838(a, l);
        s->pc += 3;
        break;
    }
    case 4: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        Mob_SetFrame(s->ctx->rows[i].layout, a);
        s->pc += 3;
        break;
    }
    case 5: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        func_088E4C00(s->ctx->rows[i].layout, a);
        s->pc += 3;
        break;
    }
    case 6: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int a = Script_Arg(s, s->pc[3]);
        s->ctx->rows[i].layout->rows[j].f30 = a;
        s->pc += 4;
        break;
    }
    case 7: {
        int i = Script_Arg(s, s->pc[1]);
        int x = Script_Arg(s, s->pc[2]);
        int y = Script_Arg(s, s->pc[3]);
        int z = Script_Arg(s, s->pc[4]);
        Layout *l = s->ctx->rows[i].layout;
        v.x = (float)x;
        v.y = (float)y;
        v.z = (float)z;
        func_088E4E24(l, &v);
        s->pc += 5;
        break;
    }
    case 8: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        Script_Arg(s, s->pc[3]);
        s->ctx->rows[i].layout->rows[j].f0 |= 0x400;
        s->pc += 4;
        break;
    }
    case 9: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        Script_Arg(s, s->pc[3]);
        s->ctx->rows[i].layout->rows[j].f0 &= ~0x400;
        s->pc += 4;
        break;
    }
    case 10: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        int c = Script_Arg(s, s->pc[4]);
        func_088E4ED8(s->ctx->rows[i].layout, a, b, c);
        s->pc += 5;
        break;
    }
    case 11: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        Mob_SetPartFrame(s->ctx->rows[i].layout, a, b);
        s->pc += 4;
        break;
    }
    case 12: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        func_088E4B74(s->ctx->rows[i].layout, a);
        s->pc += 3;
        break;
    }
    case 13: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        func_088E4BB8(s->ctx->rows[i].layout, a);
        s->pc += 3;
        break;
    }
    case 14: {
        int n = Script_Arg(s, s->pc[1]);
        if (D_08B5D290.f8C->names == 0) {
            D_08B5D290.f8C->names = (char *)Mem_NewArray(n << 5);
            memset(D_08B5D290.f8C->names, 0, n << 5);
        }
        s->pc += 2;
        break;
    }
    case 15: {
        int n;
        int i = Script_Arg(s, s->pc[1]);
        strcpy(D_08B5D290.f8C->names + i * 32, (const char *)(s->pc + 2));
        pc = s->pc;
        n = strlen((const char *)(pc + 2)) + 1;
        pc += ((n + 3) & ~3) / 4 + 2;
        s->pc = pc;
        break;
    }
    }
    return s->pc;
}
