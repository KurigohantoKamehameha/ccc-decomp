#include "game/if_model.h"
#include "game/if_model_funcs.h"
#include "game/task_funcs.h"
#include "game/if_model_globals.h"
#include "game/task_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int IfModel_vtable;

void *IfModel_Ctor(IfModel *model, int index, int arg2, int arg3)
{
    Task_Ctor((Task *)model, 0);
    model->vtable = &IfModel_vtable;
    model->mob = 0;
    model->hidden = arg2;
    model->priority = arg3;
    Task_AddChild((Task *)g_RootTask, (Task *)model);
    IfModel_BeginLoad(model, index);
    g_IfModel = model;
    return model;
}

#ifdef __cplusplus
}
#endif
