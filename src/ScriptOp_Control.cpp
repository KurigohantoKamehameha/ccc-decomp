#include "game/script.h"
#include "game/script_state.h"

struct ScriptView : Script {
    ScriptView();
};

struct Task {
    char p[0x50];
    unsigned int scriptFlags;
    char p54[0xE0 - 0x54];
    char matrix[0x40];
    int layer;
    char p124[0x140 - 0x124];
    Task();
};

extern "C" void *Mem_New(int);

inline void *operator new(unsigned n)
{
    return Mem_New(n);
}

extern "C" void *Mem_NewArray(int);
extern "C" void *memset(void *, int, unsigned int);
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" unsigned int strlen(const char *);
extern "C" void Mem_FreeHeap3(void *);
extern "C" int ScriptTask_LoadFile(Task *, int *);
extern "C" void *ScriptTask_FindById(int);
extern "C" void *__vec_new(void *, int, int, void *);
extern "C" void __vec_delete(void *, int, int, void *, int, int);
extern "C" void Script_Dtor(ScriptView *, int);
#define SKIP_STR(p)                                                                                                    \
    do {                                                                                                               \
        int *p_ = (p);                                                                                                 \
        int n_ = strlen((const char *)p_) + 1;                                                                         \
        (p) = p_ + ((n_ + 3) & ~3) / 4;                                                                                \
    } while (0)

extern "C" int *ScriptOp_Control(ScriptView *s)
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
        s->owner->flags |= 1;
        s->pc = 0;
        break;
    case 2:
        if (s->wait == 0) {
            Script_ReadOpOperand(s, s->pc, &a);
            s->timer = 0;
            s->wait = *a << 8;
            return 0;
        }
        s->timer += s->owner->speed;
        if (s->timer < s->wait)
            return 0;
        s->timer = 0;
        s->wait = 0;
        s->pc = s->pc + 3;
        break;
    case 3:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->owner->varCount = *a;
        s->owner->vars = (int *)Mem_NewArray(s->owner->varCount << 2);
        memset(s->vars, 0, s->owner->varCount << 2);
        break;
    case 4:
        if (s->owner->vars) {
            if (!(s->flags & 0x40))
                Mem_FreeHeap3(s->owner->vars);
            s->owner->varCount = 0;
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
            t->scriptFlags |= 4;
            memcpy(t->matrix, s->mtx, 0x40);
            t->layer = s->layer;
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
        if (--s->timer != 0)
            return 0;
        s->pc = s->pc + 3;
        break;
    case 7:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->owner->speed = *a;
        break;
    case 8: {
        int v = s->owner->speed;
        s->pc = s->pc + 1;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 9:
        Script_ReadOpOperand(s, s->pc, &a);
        if (ScriptTask_FindById(*a))
            return 0;
        s->pc += 3;
        break;
    case 10: {
        int i;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->subCount = *a;
        s->subs = (ScriptView *)__vec_new(0, s->subCount, sizeof(ScriptView), (void *)Script_Init);
        for (i = 0; i < s->subCount; i++) {
            s->subs[i].owner = s;
            s->subs[i].base = s->base;
        }
        break;
    }
    case 11:
        if (s->subs) {
            __vec_delete(s->subs, -1, sizeof(ScriptView), (void *)Script_Dtor, 1, 0);
            s->subs = 0;
            s->subCount = 0;
        }
        s->pc = s->pc + 1;
        break;
    case 12:
        pc = Script_ReadOpOperand(s, s->pc, &a);
        s->pc = pc;
        Script_PrepareSub(&s->owner->subs[*a], *pc);
        s->pc += 1;
        break;
    case 13:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->owner->subs[*a].pc = 0;
        s->owner->subs[*a].frameCode = 0;
        s->owner->subs[*a].f10 = 0;
        break;
    case 14:
        pc = Script_ReadOpOperand(s, s->pc, &a);
        if (s->owner->subs[*a].pc)
            return 0;
        s->pc = pc;
        break;
    case 15: {
        int off = s->pc[1];
        s->f10 = (int *)(s->base + off);
    }
        s->pc = s->pc + 2;
        break;
    case 16: {
        int off = s->pc[1];
        s->frameCode = (int *)(s->base + off);
    }
        s->pc = s->pc + 2;
        break;
    case 17: {
        int off = s->pc[1];
        s->exitCode = (int *)(s->base + off);
    }
        s->pc = s->pc + 2;
        break;
    case 18:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->owner->flags |= *a;
        break;
    case 19:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        s->owner->flags |= *a;
        break;
    case 20: {
        ScriptView *n;
        s->pc = s->pc + 1;
        n = new ScriptView;
        Script_LoadFile(n, s->str);
        s->res = (int)n;
        s->res2 = (int)n;
        SKIP_STR(s->pc);
        break;
    }
    case 21:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Script_Dtor((ScriptView *)*a, 3);
        break;
    case 22:
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        Script_Update((ScriptView *)*a, 1);
        break;
    case 23:
        s->pc = Script_ReadOpOperands2(s, s->pc, &a, &b);
        s->pc = Script_ReadOperand(s, s->pc, &c);
        if (*a != 0) {
            s->owner->vars = (int *)*a;
            s->owner->varCount = *b;
            s->res = 1;
            s->flags |= 0x40;
            s->res2 = 1;
        } else {
            s->owner->varCount = *c;
            s->owner->vars = (int *)Mem_NewArray(s->owner->varCount << 2);
            memset(s->vars, 0, s->owner->varCount << 2);
            s->res = 0;
            s->res2 = 0;
        }
        break;
    case 24: {
        int v;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        v = (int)s->owner->subs[*a].pc;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 25: {
        int v;
        s->pc = Script_ReadOpOperand(s, s->pc, &a);
        v = s->owner->flags & *a;
        s->res = v;
        s->res2 = v;
        break;
    }
    case 26:
        s->f10 = 0;
        s->pc = s->pc + 1;
        break;
    case 27:
        s->frameCode = 0;
        s->pc = s->pc + 1;
        break;
    case 28:
        s->exitCode = 0;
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
