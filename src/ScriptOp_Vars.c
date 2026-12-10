typedef struct Ctx { char pad0[0x4C]; int *vars; } Ctx;
typedef struct Script { char pad0[8]; int *pc; char padC[0xD4 - 0xC]; Ctx *ctx; } Script;
int Script_Arg(Script *s, int a);
int func_0893ADC8(Script *s, int a);
int *ScriptOp_Vars(Script *s)
{
    int v = Script_Arg(s, s->pc[1]);
    int idx = func_0893ADC8(s, s->pc[2]);
    switch ((s->pc[0] >> 8) & 0xFF) {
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
    s->pc += 3;
    return s->pc;
}
