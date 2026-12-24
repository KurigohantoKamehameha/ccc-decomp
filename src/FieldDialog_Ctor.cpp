#include "game/funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/field_dialog_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void Task_SetPriority(void *, int);
extern int g_RootTask;
extern int FieldDialog_vtable;

void *FieldDialog_Ctor(FieldDialog *fieldDialog)
{
    Task_Ctor(fieldDialog, 0);
    (*(int **)((char *)fieldDialog + 0x44)) = &FieldDialog_vtable;
    PopupDialog_Ctor((PopupDialog *)(void *)((signed char *)fieldDialog + 0x50));
    Task_AddChild(g_RootTask, (int)(fieldDialog));
    Task_SetPriority(fieldDialog, 4);
    return fieldDialog;
}

#ifdef __cplusplus
}
#endif
