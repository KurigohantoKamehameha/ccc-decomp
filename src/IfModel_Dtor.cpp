#include "game/funcs.h"
#include "game/if_model.h"
extern "C" char IfModel_vtable[1];
extern "C" void *g_IfModel;
extern "C" void IfModel_Unload(struct IfModel *);

extern "C" void IfModel_Dtor(struct IfModel *model, int f)
{
    if (model) {
        model->vtable = IfModel_vtable;
        IfModel_Unload(model);
        g_IfModel = 0;
        Task_Dtor(model, 0);
        if (f & 1)
            Mem_Free(model);
    }
}
