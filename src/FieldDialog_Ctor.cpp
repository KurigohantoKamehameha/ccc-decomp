#include "game/popup_dialog_funcs.h"
#include "game/field_dialog_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/field_dialog_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void *FieldDialog_Ctor(FieldDialog *fieldDialog)
{
    Task_Ctor((Task *)fieldDialog, 0);
    (*(int **)((char *)fieldDialog + 0x44)) = (int *)&FieldDialog_vtable;
    PopupDialog_Ctor((PopupDialog *)(void *)((signed char *)fieldDialog + 0x50));
    Task_AddChild((Task *)g_RootTask, (Task *)fieldDialog);
    Task_SetPriority((Task *)fieldDialog, 4);
    return fieldDialog;
}

#ifdef __cplusplus
}
#endif
