#include "game/save_menu.h"
#include "game/flag_funcs.h"
#include "game/save_dialog_funcs.h"
#include "game/save_dialog_task_funcs.h"
#include "game/save_menu_funcs.h"
#include "game/system_dialog_funcs.h"

extern "C" {
typedef struct Resource
{
    char pad[0x48];
    char *task;
} Resource;

extern Resource *g_SystemDialog;
extern const char SaveMenu_Finish_method[1];
extern void SaveMenu_SetState(void *, const char *, void *);

void SaveMenu_UpdateAutoSave(SaveMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        SaveMenu_SetPhase(&menu->state, 1);
        SaveDialogTask_Request((SaveDialogTask *)g_SystemDialog->task, 3);
        break;
    case 1:
        if (!SystemDialog_IsBusy((SystemDialog *)g_SystemDialog)) {
            if (!SaveDialog_GetResult((SaveDialog *)(g_SystemDialog->task + 0x48), 0))
                Flag_Set(0x7B, 1);
            SaveMenu_SetPhase(&menu->state, 2);
        }
        break;
    case 2:
        SaveMenu_SetState(((char *)&menu->state), SaveMenu_Finish_method, 0);
        break;
    }
}
}
