typedef struct { float a; float b0; float b; float b1; unsigned int flags; char q[8]; } Cell;
typedef struct { unsigned int f0; char pad[0xE8 - 4]; Cell c[8]; char tail[480 - 0xE8 - 8 * 28]; } Row;
typedef struct { char p[0x88]; Row *rows; } Ctx;
typedef struct Script { char p0[8]; int *pc; char pC[0xD4 - 0xC]; Ctx *ctx; } Script;
int Script_Arg(Script *s, int a);
void func_0891BF8C(Script *s, int a, int b, int c, int d, int mode);
int *ScriptOp_23(Script *s)
{
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int v = Script_Arg(s, s->pc[3]);
        s->ctx->rows[i].c[j].a = (float)v;
        s->ctx->rows[i].c[j].flags &= ~0xF;
        s->ctx->rows[i].c[j].flags |= 0x80000000;
        s->ctx->rows[i].f0 |= 3;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    case 1: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int v = Script_Arg(s, s->pc[3]);
        s->ctx->rows[i].c[j].b = (float)v;
        s->ctx->rows[i].c[j].flags &= ~0xF;
        s->ctx->rows[i].c[j].flags |= 0x80000001;
        s->ctx->rows[i].f0 |= 1;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    case 2: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        func_0891BF8C(s, a, b, c, d, 1);
        pc = s->pc + 5;
        s->pc = pc;
        break;
    }
    case 3: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        func_0891BF8C(s, a, b, c, d, 2);
        pc = s->pc + 5;
        s->pc = pc;
        break;
    }
    case 4: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        func_0891BF8C(s, a, b, c, d, 3);
        pc = s->pc + 5;
        s->pc = pc;
        break;
    }
    }
    return pc;
}
