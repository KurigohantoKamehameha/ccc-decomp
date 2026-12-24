#include "game/layout_res.h"
#include "game/mem_funcs.h"
#include "game/libc_funcs.h"
struct LayoutRes;

extern "C" {
typedef struct E {
    char pad[0x60];
    void *varBase;
    char pad2[0x20];
    int taskCount;
    char pad3[0x58];
} E;

int LayoutRes_CreateVars(LayoutRes *res)
{
    int i;
    if (((LayoutResEntry *)res)->vars)
        return 1;
    ((LayoutResEntry *)res)->vars = (int)Mem_NewArray(((E *)((LayoutResEntry *)res)->scripts)->taskCount * 4);
    if (((LayoutResEntry *)res)->vars == 0)
        return 0;
    memset((void *)((LayoutResEntry *)res)->vars, 0, ((E *)((LayoutResEntry *)res)->scripts)->taskCount * 4);
    ((E *)((LayoutResEntry *)res)->scripts)->varBase = (void *)((LayoutResEntry *)res)->vars;
    for (i = 1; i < ((LayoutResEntry *)res)->count; i++) {
        ((E *)((LayoutResEntry *)res)->scripts)[i].varBase = ((E *)((LayoutResEntry *)res)->scripts)[0].varBase;
    }
    return 1;
}
}
