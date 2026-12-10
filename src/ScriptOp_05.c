typedef struct Ctx { char pad0[0x4C]; int *vars; } Ctx;
typedef struct Script { char pad0[8]; int *pc; char padC[0xD4 - 0xC]; Ctx *ctx; } Script;
int *Script_ReadOpOperand(Script *s, int *pc, int **out);
int *ScriptOp_05(Script *s)
{
    int op = (s->pc[0] >> 8) & 0xFF;
    int *val = 0;
    int v;
    int idx;
    s->pc = Script_ReadOpOperand(s, s->pc, &val);
    v = *val;
    idx = s->pc[0];
    switch (op) {
    case 0:
        s->ctx->vars[idx] = v;
        break;
    case 1:
        s->ctx->vars[idx] += v;
        break;
    case 2:
        s->ctx->vars[idx] -= v;
        break;
    case 3:
        s->ctx->vars[idx] *= v;
        break;
    case 4:
        s->ctx->vars[idx] /= v;
        break;
    case 5:
        s->ctx->vars[idx] %= v;
        break;
    }
    s->pc += 2;
    return s->pc;
}
