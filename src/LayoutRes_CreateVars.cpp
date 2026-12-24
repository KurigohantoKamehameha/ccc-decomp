#include "game/funcs.h"
#include "game/layout_res.h"

extern "C" {
typedef struct E {
    char pad[0x60];
    void *varBase;
    char pad2[0x20];
    int taskCount;
    char pad3[0x58];
} E;

extern void *memset(void *, int, unsigned int);

int LayoutRes_CreateVars(LayoutResEntry *o)
{
    int i;
    if (o->vars)
        return 1;
    o->vars = (int)Mem_NewArray(((E *)o->scripts)->taskCount * 4);
    if (o->vars == 0)
        return 0;
    memset((void *)o->vars, 0, ((E *)o->scripts)->taskCount * 4);
    ((E *)o->scripts)->varBase = (void *)o->vars;
    for (i = 1; i < o->count; i++) {
        ((E *)o->scripts)[i].varBase = ((E *)o->scripts)[0].varBase;
    }
    return 1;
}
}
