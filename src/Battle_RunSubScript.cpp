#include "game/script.h"
#include "game/battle_funcs.h"
#include "game/script_funcs.h"
extern "C" {
typedef struct C C;
typedef struct B B;
typedef struct S S;

struct C {
    char pad[0x8];
    int a[1];
};

struct B {
    char pad[0x44];
    struct C *c;
};

struct S {
    char pad[0xE0];
    struct B *b;
};

extern void Battle_RunSubScript(void *sArg, int i)
{
    S *s = (S *)sArg;
    int *new_var;
    Script_PrepareSub((Script *)s->b, (new_var = s->b->c->a)[i]);
}
}
