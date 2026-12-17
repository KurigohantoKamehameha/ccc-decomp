typedef struct { float a; float b; float x; float y; float z; unsigned int flags; char p[8]; } Cell;
typedef struct { unsigned int f0; char pad[0x34 - 4]; Cell c[13]; char tail[480 - 0x34 - 13 * 32]; } Row;
typedef struct { char p[0x4C]; int *vars; char p50[0x88 - 0x50]; Row *rows; } Ctx;
typedef struct Script { char p0[8]; int *pc; char pC[0xD4 - 0xC]; Ctx *ctx; } Script;
int Script_Arg(Script *s, int a);
int func_0893ADC8(Script *s, int a);
void func_0891BDD8(Script *s, int a, int b, int c, int d, int mode);
int *ScriptOp_21(Script *s)
{
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int v = Script_Arg(s, s->pc[3]);
        s->ctx->rows[i].c[j].b = s->ctx->rows[i].c[j].a = (float)v;
        s->ctx->rows[i].c[j].flags |= 0x80000000;
        s->ctx->rows[i].f0 |= 3;
        s->pc += 4;
        break;
    }
    case 1: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        func_0891BDD8(s, a, b, c, d, 0);
        s->pc += 5;
        break;
    }
    case 2: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        func_0891BDD8(s, a, b, c, d, 1);
        s->pc += 5;
        break;
    }
    case 3: {
        int a = Script_Arg(s, s->pc[1]);
        int b = Script_Arg(s, s->pc[2]);
        int c = Script_Arg(s, s->pc[3]);
        int d = Script_Arg(s, s->pc[4]);
        func_0891BDD8(s, a, b, c, d, 2);
        s->pc += 5;
        break;
    }
    case 4: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int x = Script_Arg(s, s->pc[3]);
        int y = Script_Arg(s, s->pc[4]);
        int z = Script_Arg(s, s->pc[5]);
        s->ctx->rows[i].c[j].x = (float)x;
        s->ctx->rows[i].c[j].y = (float)y;
        s->ctx->rows[i].c[j].z = (float)z;
        s->ctx->rows[i].c[j].flags &= ~0x3F;
        s->ctx->rows[i].c[j].flags |= 0x80000008;
        s->ctx->rows[i].f0 |= 1;
        s->pc += 6;
        break;
    }
    case 5: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int z = Script_Arg(s, s->pc[3]);
        s->ctx->rows[i].c[j].z = (float)z;
        s->ctx->rows[i].c[j].flags &= ~0x3F;
        s->ctx->rows[i].c[j].flags |= 0x80000020;
        s->ctx->rows[i].f0 |= 1;
        s->pc += 4;
        break;
    }
    case 6: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int x = Script_Arg(s, s->pc[3]);
        int y = Script_Arg(s, s->pc[4]);
        int z = Script_Arg(s, s->pc[5]);
        s->ctx->rows[i].c[j].x = (float)x;
        s->ctx->rows[i].c[j].y = (float)y;
        s->ctx->rows[i].c[j].z = (float)z / 100.0f;
        s->ctx->rows[i].c[j].flags &= ~0x3F;
        s->ctx->rows[i].c[j].flags |= 0x80000008;
        s->ctx->rows[i].f0 |= 1;
        s->pc += 6;
        break;
    }
    case 50: {
        int i = Script_Arg(s, s->pc[1]);
        int j = Script_Arg(s, s->pc[2]);
        int k = func_0893ADC8(s, s->pc[3]);
        s->ctx->vars[k] = (int)s->ctx->rows[i].c[j].b;
        s->pc += 4;
        break;
    }
    }
    return s->pc;
}
