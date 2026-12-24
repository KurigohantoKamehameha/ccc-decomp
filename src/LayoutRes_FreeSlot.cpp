#include "game/layout_res.h"
#include "game/mem_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/field_obj_globals.h"
#include "game/layout_res_globals.h"

extern "C" char Script_Dtor[];

extern "C" {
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
