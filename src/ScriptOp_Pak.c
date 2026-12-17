typedef struct Script { char p0[8]; union { int *pc; char *str; }; char pC[0x70 - 0xC]; int res; int res2; } Script;
typedef struct { char p[0x68]; int f68; } Save;
extern Save g_Save;
extern char D_08A1D950[1];
extern char D_08A1D95C[1];
int *Script_ReadOpOperand(Script *s, int *pc, int **a);
int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);
void Pak_Request(int *path, int a, int b, int c, int d);
int Pak_PendingCount(void);
void func_0890D438(int a, int b);
int func_08805944(void);
int sprintf(char *buf, const char *fmt, ...);
void criFs_BeginGroup(char *name, int a);
void criFs_EndGroup(void);
void Pak_Release(int *name);
unsigned int strlen(const char *s);
int *ScriptOp_Pak(Script *s)
{
    int *a;
    int *b;
    char buf[32];
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int n;
        s->pc = Script_ReadOpOperand(s, pc, &a);
        Pak_Request(s->pc, *a, -1, 0, 0);
        pc = s->pc;
        n = strlen((const char *)pc) + 1;
        pc += ((n + 3) & ~3) / 4;
        s->pc = pc;
        break;
    }
    case 1: {
        int v = Pak_PendingCount();
        s->res = v;
        s->res2 = v;
        pc = s->pc + 1;
        s->pc = pc;
        break;
    }
    case 2:
        pc = Script_ReadOpOperands2(s, pc, &a, &b);
        s->pc = pc;
        func_0890D438(*a, *b);
        pc = s->pc;
        break;
    case 3:
        if (Pak_PendingCount()) return 0;
        pc = s->pc + 1;
        s->pc = pc;
        break;
    case 10: {
        int n = func_08805944();
        if (n == -1) sprintf(buf, D_08A1D950, g_Save.f68);
        else sprintf(buf, D_08A1D95C, n);
        criFs_BeginGroup(buf, 0);
        pc = s->pc + 1;
        s->pc = pc;
        break;
    }
    case 11:
        criFs_EndGroup();
        pc = s->pc + 1;
        s->pc = pc;
        break;
    case 12: {
        int n;
        Pak_Release(pc + 1);
        pc = s->pc;
        n = strlen((const char *)(pc + 1)) + 1;
        pc += ((n + 3) & ~3) / 4 + 1;
        s->pc = pc;
        break;
    }
    }
    return pc;
}
