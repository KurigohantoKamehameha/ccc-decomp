typedef struct { unsigned int f0; char pad[0x184 - 4]; int f184; int f188; int f18C; unsigned int f190; int f194; int f198; char tail[480 - 0x19C]; } Row;
typedef struct { char p[0x88]; Row *rows; } Ctx;
typedef struct Script { char p0[8]; int *pc; char pC[0xD4 - 0xC]; Ctx *ctx; } Script;
int Script_Arg(Script *s, int a);
int *ScriptOp_RenderAnim(Script *s)
{
    int *pc = s->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        int i = Script_Arg(s, s->pc[1]);
        int v = Script_Arg(s, s->pc[2]);
        s->ctx->rows[i].f184 = v;
        s->ctx->rows[i].f0 |= 1;
        pc = s->pc + 3;
        s->pc = pc;
        break;
    }
    case 1: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        s->ctx->rows[i].f188 = s->ctx->rows[i].f184;
        s->ctx->rows[i].f18C = a;
        s->ctx->rows[i].f198 = b;
        s->ctx->rows[i].f194 = 0;
        s->ctx->rows[i].f190 &= ~0xF;
        s->ctx->rows[i].f190 |= 1;
        s->ctx->rows[i].f0 |= 1;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    case 2: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        s->ctx->rows[i].f188 = s->ctx->rows[i].f184;
        s->ctx->rows[i].f18C = a;
        s->ctx->rows[i].f198 = b;
        s->ctx->rows[i].f194 = 0;
        s->ctx->rows[i].f190 &= ~0xF;
        s->ctx->rows[i].f190 |= 2;
        s->ctx->rows[i].f0 |= 1;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    case 3: {
        int i = Script_Arg(s, s->pc[1]);
        int a = Script_Arg(s, s->pc[2]);
        int b = Script_Arg(s, s->pc[3]);
        s->ctx->rows[i].f188 = s->ctx->rows[i].f184;
        s->ctx->rows[i].f18C = a;
        s->ctx->rows[i].f198 = b;
        s->ctx->rows[i].f194 = 0;
        s->ctx->rows[i].f190 &= ~0xF;
        s->ctx->rows[i].f190 |= 8;
        s->ctx->rows[i].f0 |= 1;
        pc = s->pc + 4;
        s->pc = pc;
        break;
    }
    }
    return pc;
}
