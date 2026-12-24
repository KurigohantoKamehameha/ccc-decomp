#include "game/save_dialog_task_funcs.h"
#include "game/save_dialog_funcs.h"
#include "game/task_funcs.h"
#include "game/save_dialog_task_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void *SaveDialogTask_Ctor(void *arg0)
{
    Task_Ctor((Task *)arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = (int *)&SaveDialogTask_vtable;
    SaveDialog_Ctor((SaveDialog *)(void *)((signed char *)arg0 + 0x48));
    (*(signed char *)((char *)arg0 + 0x690)) = 0;
    (*(int *)((char *)arg0 + 0x68C)) = -1;
    return arg0;
}

#ifdef __cplusplus
}
#endif
