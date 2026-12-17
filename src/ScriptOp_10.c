typedef struct { int f0; int state; } Btn;
typedef struct { char p[8]; Btn btn[1]; } Pad;
typedef struct Script { char p0[8]; int *pc; char pC[0x70 - 0xC]; int res; int res2; } Script;
extern Pad g_Pad;
int *Script_ReadOpOperand(Script *s, int *pc, int **a);
int func_0890E978(Pad *p, int b);
int *ScriptOp_10(Script *s)
{
    int *a;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int st, r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        st = g_Pad.btn[*a].state;
        r = 0;
        if (st == 0 || st == 1) r = 1;
        r = (unsigned char)r;
        s->res = r;
        s->res2 = r;
        break;
    }
    case 1: {
        int r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = (unsigned char)(g_Pad.btn[*a].state == 0);
        s->res = r;
        s->res2 = r;
        break;
    }
    case 2: {
        int st, r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        st = g_Pad.btn[*a].state;
        r = 0;
        if (st == 2 || st == 3) r = 1;
        r = (unsigned char)r;
        s->res = r;
        s->res2 = r;
        break;
    }
    case 3: {
        int r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = (unsigned char)(g_Pad.btn[*a].state == 2);
        s->res = r;
        s->res2 = r;
        break;
    }
    case 4: {
        int r;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        r = func_0890E978(&g_Pad, *a);
        s->res = r;
        s->res2 = r;
        break;
    }
    }
    return s->pc;
}
