#include "game/script_state.h"
#include "game/script_funcs.h"
extern "C" {
typedef struct TT TT;
typedef struct Script Script;

struct TT {
    int a;
    int b;
};

extern int Script_AttachFile(Script *script, int *tArg)
{
    TT *t = (TT *)tArg;
    int *new_var2;
    volatile unsigned long new_var5;
    struct Script *new_var3;
    struct Script *new_var;
    struct Script *new_var4;
    int new_var6;
    script->owner = script;
    new_var = script;
    new_var->base = (char *)t;
    new_var2 = &t->a;
    new_var5 = 0;
    new_var3 = new_var;
    new_var6 = *new_var2;
    new_var3->pc = (int *)(new_var3->base - (-new_var6));
    new_var4 = new_var3;
    new_var4->exitCode = (int *)(new_var->base + t->b);
    new_var->frameCode = (int *)((new_var5, new_var5));
    new_var3->f10 = (int *)new_var5;
    return 1;
}
}
