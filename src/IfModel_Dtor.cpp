#include "game/if_model.h"
#include "game/if_model_funcs.h"
#include "game/mem_funcs.h"
#include "game/task_funcs.h"
#include "game/if_model_globals.h"
extern "C" char IfModel_vtable[1];

void IfModel_Dtor(IfModel *model, int f)
{
    if (model) {
        model->vtable = IfModel_vtable;
        IfModel_Unload(model);
        g_IfModel = 0;
        Task_Dtor((Task *)model, 0);
        if (f & 1)
            Mem_Free(model);
    }
}
