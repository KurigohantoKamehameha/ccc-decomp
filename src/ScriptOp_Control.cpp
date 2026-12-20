struct Script {
    unsigned int flags;
    int f4;
    union { int *pc; char *str; };
    char *fC;
    char *f10;
    char *f14;
    char p18[0x44 - 0x18];
    char *base;
    int nvars;
    int *vars;
    char p50[0x68 - 0x50];
    int wait;
    int timer;
    int res;
    int res2;
    int nsubs;
    Script *subs;
    char p80[0x90 - 0x80];
    char f90[0x40];
    int fD0;
    Script *ctx;
    char pD8[8];
    Script();
};
struct Task { char p[0x50]; unsigned int f50; char p54[0xE0 - 0x54]; char fE0[0x40]; int f120; char p124[0x140 - 0x124]; Task(); };
extern "C" void *Mem_New(int);
inline void *operator new(unsigned n) { return Mem_New(n); }
extern "C" void *Mem_NewArray(int);
extern "C" void *memset(void *, int, unsigned int);
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" unsigned int strlen(const char *);
extern "C" int *Script_ReadOpOperand(Script *s, int *pc, int **a);
extern "C" int *Script_ReadOpOperands2(Script *s, int *pc, int **a, int **b);
extern "C" int *Script_ReadOperand(Script *s, int *pc, int **a);
extern "C" void Mem_FreeHeap3(void *);
extern "C" int ScriptTask_LoadFile(Task *, int *);
extern "C" void *func_0893A60C(int);
extern "C" void *__vec_new(void *, int, int, void *);
extern "C" void __vec_delete(void *, int, int, void *, int, int);
extern "C" void Script_Init(Script *);
extern "C" void func_0893A76C(Script *, int);
extern "C" void Script_PrepareSub(Script *, int);
extern "C" void Script_LoadFile(Script *, int *);
extern "C" void Script_Update(Script *, int);
#define SKIP_STR(p) do { int *p_ = (p); int n_ = strlen((const char *)p_) + 1; (p) = p_ + ((n_ + 3) & ~3) / 4; } while (0)
extern "C" int *ScriptOp_Control(Script *s)
{
    int *a;
    int *b;
    int *c;
    int *pc;
    switch ((s->pc[0] >> 8) & 0xFF) {
    case 0:
        s->pc = 0;
        break;
    case 1:
        s->ctx->flags |= 1;
        s->pc = 0;
        break;
    case 2:
        if (s->wait == 0) {
            Script_ReadOpOperand(s, s->pc, &a);
            s->timer = 0;
            s->wait = *a << 8;
            return 0;
        }
        s->timer += s->ctx->f4;
        if (s->timer < s->wait) return 0;
        s->timer = 0;
        s->wait = 0;
        s->pc = s->pc + 3;
        break;
    case 3:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->ctx->nvars = *a;
        s->ctx->vars = (int *)Mem_NewArray(s->ctx->nvars << 2);
        memset(s->vars, 0, s->ctx->nvars << 2);
        break;
    case 4:
        if (s->ctx->vars) {
            if (!(s->flags & 0x40)) Mem_FreeHeap3(s->ctx->vars);
            s->ctx->nvars = 0;
        }
        s->pc = s->pc + 1;
        break;
    case 5: {
        Task *t = new Task;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        {
            int r = ScriptTask_LoadFile(t, s->pc);
            s->res = r;
            s->res2 = r;
        }
        if (s->flags & 4) {
            t->f50 |= 4;
            memcpy(t->fE0, s->f90, 0x40);
            t->f120 = s->fD0;
        }
        SKIP_STR(s->pc);
        break;
    }
    case 6:
        if (s->timer == 0) {
            Script_ReadOpOperand(s, s->pc, &a);
            s->timer = *a;
            return 0;
        }
        if (--s->timer != 0) return 0;
        s->pc = s->pc + 3;
        break;
    case 7:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->ctx->f4 = *a;
        break;
    case 8: {
        int v = s->ctx->f4;
        s->pc = s->pc + 1;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 9:
        Script_ReadOpOperand(s, s->pc, &a);
        if (func_0893A60C(*a)) return 0;
        s->pc += 3;
        break;
    case 10: {
        int i;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->nsubs = *a;
        s->subs = (Script *)__vec_new(0, s->nsubs, sizeof(Script), (void *)Script_Init);
        for (i = 0; i < s->nsubs; i++) {
            s->subs[i].ctx = s;
            s->subs[i].base = s->base;
        }
        break;
    }
    case 11:
        if (s->subs) {
            __vec_delete(s->subs, -1, sizeof(Script), (void *)func_0893A76C, 1, 0);
            s->subs = 0;
            s->nsubs = 0;
        }
        s->pc = s->pc + 1;
        break;
    case 12:
        pc = Script_ReadOpOperand(s, s->pc, &a);
        s->pc = pc;
        Script_PrepareSub(&s->ctx->subs[*a], *pc);
        s->pc += 1;
        break;
    case 13:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->ctx->subs[*a].pc = 0;
        s->ctx->subs[*a].f14 = 0;
        s->ctx->subs[*a].f10 = 0;
        break;
    case 14:
        pc = Script_ReadOpOperand(s, s->pc, &a);
        if (s->ctx->subs[*a].pc) return 0;
        s->pc = pc;
        break;
    case 15:
        {
            int off = s->pc[1];
            s->f10 = s->base + off;
        }
        s->pc = s->pc + 2;
        break;
    case 16:
        {
            int off = s->pc[1];
            s->f14 = s->base + off;
        }
        s->pc = s->pc + 2;
        break;
    case 17:
        {
            int off = s->pc[1];
            s->fC = s->base + off;
        }
        s->pc = s->pc + 2;
        break;
    case 18:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->ctx->flags |= *a;
        break;
    case 19:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->ctx->flags |= *a;
        break;
    case 20: {
        Script *n;
        s->pc = s->pc + 1;
        n = new Script;
        Script_LoadFile(n, s->pc);
        s->res = (int)n;
        s->res2 = (int)n;
        SKIP_STR(s->pc);
        break;
    }
    case 21:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        func_0893A76C((Script *)*a, 3);
        break;
    case 22:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Script_Update((Script *)*a, 1);
        break;
    case 23:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        if (*a != 0) {
            s->ctx->vars = (int *)*a;
            s->ctx->nvars = *b;
            s->res = 1;
            s->flags |= 0x40;
            s->res2 = 1;
        } else {
            s->ctx->nvars = *c;
            s->ctx->vars = (int *)Mem_NewArray(s->ctx->nvars << 2);
            memset(s->vars, 0, s->ctx->nvars << 2);
            s->res = 0;
            s->res2 = 0;
        }
        break;
    case 24: {
        int v;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        v = (int)s->ctx->subs[*a].pc;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 25: {
        int v;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        v = s->ctx->flags & *a;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 26:
        s->f10 = 0;
        s->pc = s->pc + 1;
        break;
    case 27:
        s->f14 = 0;
        s->pc = s->pc + 1;
        break;
    case 28:
        s->fC = 0;
        s->pc = s->pc + 1;
        break;
    case 50: {
        int n;
        pc = s->pc + 1;
        s->pc = pc;
        n = strlen(s->str) + 1;
        s->pc = pc + ((n + 3) & ~3) / 4;
        break;
    }
    case 51:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        break;
    case 52:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        break;
    case 53:
        pc = Script_ReadOpOperand(s, s->pc, &a);
        s->pc = pc;
    case 54:
        s->pc = s->pc + 2;
        break;
    case 55:
        s->pc = s->pc + 2;
        break;
    case 98: {
        int n;
        pc = s->pc + 1;
        s->pc = pc;
        n = strlen(s->str) + 1;
        pc += ((n + 3) & ~3) / 4;
        s->pc = pc;
        n = strlen(s->str) + 1;
        s->pc = pc + ((n + 3) & ~3) / 4;
        break;
    }
    case 99:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        break;
    case 100: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = *a == *b;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 101: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = *a != *b;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 102: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = *a < *b;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 103: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = *a <= *b;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 104: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = *a > *b;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 105: {
        int v;
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        v = *a >= *b;
        s->res = v;
        s->res2 = v;
        break;
    }
    }
    return s->pc;
}
