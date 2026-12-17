typedef struct { float f; char p[12]; unsigned int flags; char q[8]; } Cell;
typedef struct { unsigned int f0; char pad[0x90]; Cell c[11]; char tail[480 - 0x94 - 11 * 28]; } Row;
typedef struct { char p[0x88]; Row *rows; } Ctx;
typedef struct Script { char p0[8]; int *pc; char pC[0xD4 - 0xC]; Ctx *ctx; } Script;
int Script_Arg(Script *s, int a);
void func_0891BEAC(Script *s, int a, int b, int c, int d, int e, int mode);
int *ScriptOp_22(Script *s)
{
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int v = Script_Arg(s, s->pc[3]);
        s->ctx->rows[i].c[j].f = (float)v;
        s->ctx->rows[i].c[j].flags &= ~7;
        s->ctx->rows[i].c[j].flags |= 0x80000000;
        s->ctx->rows[i].f0 |= 3;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    case 1: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        int e = Script_Arg(s, s->pc[5]);
        func_0891BEAC(s, a, b, c, d, e, 0);
        pc = s->pc + 6;
        s->pc = pc;
        break;
    }
    case 2: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        int e = Script_Arg(s, s->pc[5]);
        func_0891BEAC(s, a, b, c, d, e, 1);
        pc = s->pc + 6;
        s->pc = pc;
        break;
    }
    case 3: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        int e = Script_Arg(s, s->pc[5]);
        func_0891BEAC(s, a, b, c, d, e, 2);
        pc = s->pc + 6;
        s->pc = pc;
        break;
    }
    }
    return pc;
}
