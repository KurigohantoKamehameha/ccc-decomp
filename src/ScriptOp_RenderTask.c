typedef struct { unsigned int f0; int f4; int f8; int fC; int f10; int f14; int f18; char tail[480 - 0x1C]; } Row;
typedef struct { char p[0x84]; int count; Row *rows; } Ctx;
typedef struct Script { unsigned int flags; char p4[4]; int *pc; char pC[0x70 - 0xC]; int res; int res2; char p78[0xD4 - 0x78]; Ctx *ctx; } Script;
int Script_Arg(Script *s, int a);
int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);
unsigned int strlen(const char *s);
void *__vec_new(void *p, int n, int size, void *ctor);
void __vec_delete(void *p, int n, int size, void *dtor, int del, int x);
void RenderTask_Clear(Row *r);
int func_088F071C();
int func_088F0724();
void TexBank_Free(int a);
void func_088F05A0(int a, int b);
int TexBank_Load(const char *name, int a, int b);
void func_088EDDF8(int a);
void func_088EDE0C(int a);
#define SKIP_STR(o) do { int *p_ = s->pc; int n_ = strlen((const char *)(p_ + (o))) + 1; s->pc = (int *)((char *)p_ + ((((n_ + 3) & ~3) / 4) * sizeof(int) + (o) * sizeof(int))); } while (0)
int *ScriptOp_RenderTask(Script *s)
{
    int *a;
    int *b;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0: {
        int i;
        s->ctx->count = Script_Arg(s, s->pc[1]);
        s->ctx->rows = (Row *)__vec_new(0, s->ctx->count, sizeof(Row), 0);
        for (i = 0; i < s->ctx->count; i++) RenderTask_Clear(&s->ctx->rows[i]);
        s->pc += 2;
        break;
    }
    case 1:
        if (s->ctx->rows) {
            if (!(s->flags & 0x20)) __vec_delete(s->ctx->rows, -1, sizeof(Row), 0, 1, 0);
            s->ctx->rows = 0;
            s->ctx->count = 0;
        }
        s->pc += 1;
        break;
    case 2:
        { int x = Script_Arg(s, s->pc[1]); func_088F071C(s->pc + 2, x); }
        SKIP_STR(2);
        break;
    case 3:
        TexBank_Free(Script_Arg(s, s->pc[1]));
        s->pc += 2;
        break;
    case 4: {
        int x = Script_Arg(s, s->pc[1]);
        int y = Script_Arg(s, s->pc[2]);
        func_088F05A0(x, y);
        s->pc += 3;
        break;
    }
    case 5:
        {
            int x = Script_Arg(s, s->pc[1]);
            int y = Script_Arg(s, s->pc[2]);
            func_088F0724(x, s->pc + 3, y);
        }
        SKIP_STR(3);
        break;
    case 6: {
        int x = Script_Arg(s, s->pc[1]);
        TexBank_Load((const char *)(s->pc + 2), x, 0);
        SKIP_STR(2);
        break;
    }
    case 7:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        if (*a == 0) {
            s->ctx->rows = (Row *)*a;
            s->ctx->count = *b;
            s->flags |= 0x20;
            s->res = 1;
            s->res2 = 1;
        } else {
            int i;
            s->ctx->count = Script_Arg(s, s->pc[1]);
            s->ctx->rows = (Row *)__vec_new(0, s->ctx->count, sizeof(Row), 0);
            for (i = 0; i < s->ctx->count; i++) RenderTask_Clear(&s->ctx->rows[i]);
            s->res = 0;
            s->res2 = 0;
        }
        s->pc += 1;
        break;
    case 10: {
        int i = Script_Arg(s, s->pc[1]);
        int x = Script_Arg(s, s->pc[2]);
        int y = Script_Arg(s, s->pc[3]);
        int z = Script_Arg(s, s->pc[4]);
        s->ctx->rows[i].f4 = x;
        s->ctx->rows[i].f8 = y;
        s->ctx->rows[i].f10 = z;
        s->ctx->rows[i].f0 |= 1;
        s->pc += 5;
        break;
    }
    case 11:
        { int i = Script_Arg(s, s->pc[1]); RenderTask_Clear(&s->ctx->rows[i]); }
        s->pc += 2;
        break;
    case 12: {
        int i = Script_Arg(s, s->pc[1]);
        int x = Script_Arg(s, s->pc[2]);
        s->ctx->rows[i].f4 = x;
        s->ctx->rows[i].f0 |= 1;
        s->pc += 3;
        break;
    }
    case 13: {
        int i = Script_Arg(s, s->pc[1]);
        int x = Script_Arg(s, s->pc[2]);
        s->ctx->rows[i].f8 = x;
        s->ctx->rows[i].f0 |= 1;
        s->pc += 3;
        break;
    }
    case 14: {
        int i = Script_Arg(s, s->pc[1]);
        int x = Script_Arg(s, s->pc[2]);
        s->ctx->rows[i].f10 = x;
        s->ctx->rows[i].f0 |= 1;
        s->pc += 3;
        break;
    }
    case 15: {
        int i = Script_Arg(s, s->pc[1]);
        int x = Script_Arg(s, s->pc[2]);
        s->ctx->rows[i].fC = x;
        s->ctx->rows[i].f0 |= 1;
        s->pc += 3;
        break;
    }
    case 16: {
        int i = Script_Arg(s, s->pc[1]);
        int x = Script_Arg(s, s->pc[2]);
        int y = Script_Arg(s, s->pc[3]);
        s->ctx->rows[i].f14 = x;
        s->ctx->rows[i].f18 = y;
        s->ctx->rows[i].f0 |= 1;
        s->pc += 4;
        break;
    }
    case 17: {
        int i = Script_Arg(s, s->pc[1]);
        unsigned int x = Script_Arg(s, s->pc[2]);
        s->ctx->rows[i].f0 |= x;
        s->pc += 3;
        break;
    }
    case 18:
        func_088EDDF8(1);
        s->pc += 1;
        break;
    case 19: {
        int i = Script_Arg(s, s->pc[1]);
        unsigned int x = Script_Arg(s, s->pc[2]);
        s->ctx->rows[i].f4 = ((s->ctx->rows[i].f4 >> 16) << 16) | x;
        s->ctx->rows[i].f0 |= 1;
        s->pc += 3;
        break;
    }
    case 20:
        func_088EDDF8(2);
        s->pc += 1;
        break;
    case 21:
        func_088EDDF8(4);
        s->pc += 1;
        break;
    case 22:
        func_088EDE0C(4);
        s->pc += 1;
        break;
    }
    return s->pc;
}
