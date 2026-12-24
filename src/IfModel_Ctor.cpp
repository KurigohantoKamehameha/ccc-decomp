#include "game/funcs.h"
#include "game/if_model.h"

#ifdef __cplusplus
extern "C" {
#endif
void IfModel_BeginLoad(void *, int);
extern void *g_IfModel;
extern int g_TaskList;
extern int IfModel_vtable;

void *IfModel_Ctor(IfModel *model, int index, int arg2, int arg3)
{
    List_Init(model, 0);
    model->vtable = &IfModel_vtable;
    model->mob = 0;
    model->hidden = arg2;
    model->priority = arg3;
    List_PushBack(g_TaskList, (int)(model));
    IfModel_BeginLoad(model, index);
    g_IfModel = model;
    return model;
}

#ifdef __cplusplus
}
#endif
