#include "game/script.h"
#include "game/mem_funcs.h"
#include "game/file_funcs.h"
#include "game/field_obj_globals.h"

extern "C" char Script_Dtor[];

extern "C" {
void Script_Run(Script *);
void __vec_delete(void *, int, int, void *, int, int);

void Script_Release(Script *o)
{
    if (o->owner == o) {
        Script_Run(o);
        if (((void *)o->vars)) {
            if (!(o->flags & 0x40))
                Mem_FreeHeap3(((void *)o->vars));
            o->varCount = 0;
            o->vars = 0;
            o->flags &= ~0x40;
        }
        if (((void *)o->tasks)) {
            if (!(o->flags & 0x20))
                __vec_delete(((void *)o->tasks), -1, 0x1E0, 0, 1, 0);
            o->taskCount = 0;
            o->tasks = 0;
            o->flags &= ~0x20;
        }
        if (((void *)o->subs)) {
            __vec_delete(((void *)o->subs), -1, 0xE0, Script_Dtor, 1, 0);
            o->subs = 0;
            o->subCount = 0;
        }
        if (o->file) {
            if (!(o->flags & 2))
                File_Free(o->file);
            o->file = 0;
            o->flags &= ~2;
        }
        o->owner = 0;
    }
}
}
