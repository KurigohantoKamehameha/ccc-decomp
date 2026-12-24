#include "game/layout_res.h"

extern "C" {
extern struct LayoutResEntry g_LayoutRes[];
extern char Script_Dtor[];
void Mem_FreeHeap3(void *);
void __vec_delete(void *, int, int, void *, int, int);

void LayoutRes_FreeSlot(int i)
{
    struct LayoutResEntry *r = &g_LayoutRes[i];
    if (r->scripts) {
        if (r->partNames) {
            Mem_FreeHeap3((void *)r->partNames);
            r->partNames = 0;
        }
        if (r->vars) {
            Mem_FreeHeap3((void *)r->vars);
            r->vars = 0;
        }
        Mem_FreeHeap3((void *)r->used);
        __vec_delete((void *)r->scripts, -1, 0xE0, Script_Dtor, 1, 0);
        r->used = 0;
        r->scripts = 0;
        r->id = -1;
        r->count = 0;
    }
}
}
