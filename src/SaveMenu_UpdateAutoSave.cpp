#include "game/screen_state.h"
#include "game/save_menu.h"
#include "game/flag_funcs.h"
#include "game/save_dialog_funcs.h"
#include "game/save_dialog_task_funcs.h"
#include "game/save_menu_funcs.h"
#include "game/system_dialog_funcs.h"

extern "C" {
typedef struct Resource {
    char pad[0x48];
    char *task;
} Resource;

extern Resource *g_SystemDialog;
extern const ScreenStateFunc SaveMenu_Finish_method;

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
        SaveMenu_SetState(&menu->state, SaveMenu_Finish_method, 0);
        break;
    }
}
}
