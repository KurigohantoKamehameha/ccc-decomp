#include "game/layout.h"
#include "game/save_menu.h"
#include "game/layout_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/save_data_funcs.h"
#include "game/save_dialog_task_funcs.h"
#include "game/save_funcs.h"
#include "game/save_menu_funcs.h"
#include "game/se_funcs.h"
#include "game/selection_parts.h"
#include "game/system_dialog_funcs.h"

struct Dlg {
    char p[0x48];
    void *saveTask;
};

extern "C" {
extern const char SaveMenu_UpdateClose_method[1], SaveMenu_Unload_method[1];
extern Dlg *g_SystemDialog;
void SaveMenu_SetState(void *, const char *, int);

void SaveMenu_UpdateTwoEntryMain(SaveMenu *saveMenu)
{
    int m9 = 0;
    switch (saveMenu->state.phase) {
    case 0: {
        SaveMenuParams i = saveMenu->params;
        i.initialized = 1;
        SaveMenu_SetParam(&saveMenu->state, &i);
        SaveMenu_MoveCursorPart(saveMenu);
        SaveMenu_SetPhase(&saveMenu->state, 1);
        break;
    }
    case 1: {
        SaveMenuParams i = saveMenu->params;
        if (MenuInput_IsCirclePressed(-1)) {
            switch (i.cursor) {
            case 1:
                int m1 = SaveMenu_GetDecideMotion(saveMenu);
                Layout_PlayMotion(&saveMenu->layout, m1, 1, 0);
                SaveMenu_SetPhase(&saveMenu->state, 4);
                SaveDialogTask_Request((SaveDialogTask *)g_SystemDialog->saveTask, 2);
                Se_Play(3);
                break;
            case 0: {
                SaveMenu_SetPhase(&saveMenu->state, 2);
                int eqzqk = saveMenu->mode;
                int m = 1;
                int three = 3;
                if (2 == eqzqk)
                    m = 0;
                else if (three == eqzqk) {
                    int yv7743 = 2;
                    m = yv7743;
                    SaveData_SetIsClearData(1);
                }
                int m2 = SaveMenu_GetDecideMotion(saveMenu);
                Layout_PlayMotion(&saveMenu->layout, m2, 1, 0);
                Se_Play(3);
                Save_SetResumePoint(m, saveMenu->resumeArea, saveMenu->resumeEntry);
                SaveDialogTask_Request((SaveDialogTask *)g_SystemDialog->saveTask, 0);
                SaveData_SetIsClearData(0);
                break;
            }
            }
        } else if (MenuInput_IsCrossPressed(0)) {
            i.initialized = 0;
            SaveMenu_SetState(&saveMenu->state, SaveMenu_UpdateClose_method, 0);
            Se_Play(5);
        } else if (MenuInput_SelectUpDownWrap((Selection *)&i, saveMenu->entryCount, 0)) {
            if (0 == i.cursor) {
                Layout_PlayMotion(&saveMenu->layout, 2, 1, 0);
                Layout_ResetParts(&saveMenu->layout);
            } else if (i.cursor == 1) {
                Layout_PlayMotion(&saveMenu->layout, 1, 1, 0);
                Layout_ResetParts(&saveMenu->layout);
            }
        }
        SaveMenu_SetParam(&saveMenu->state, &i);
        SaveMenu_MoveCursorPart(saveMenu);
        break;
    }
    case 2:
        if (!SystemDialog_IsBusy((SystemDialog *)g_SystemDialog)) {
            int z_m3 = SaveMenu_GetDecideMotion(saveMenu);
            Layout_PlayMotion(&saveMenu->layout, z_m3, 1, 1);
            SaveMenu_SetPhase(&saveMenu->state, 3);
        }
        break;
    case 3: {
        m9 = SaveMenu_GetDecideMotion(saveMenu);
        if (Layout_IsMotionStopAt(&saveMenu->layout, m9) == 1)
            SaveMenu_SetPhase(&saveMenu->state, 1);
    } break;
    case 4:
        if (!SystemDialog_IsBusy((SystemDialog *)g_SystemDialog)) {
            int m4 = SaveMenu_GetDecideMotion(saveMenu);
            Layout_PlayMotion(&saveMenu->layout, m4, 1, 1);
            SaveMenu_SetPhase(&saveMenu->state, 5);
        }
        break;
    case 5:
        if (Layout_IsMotionStop(&saveMenu->layout))
            SaveMenu_SetPhase(&saveMenu->state, 1);
        break;
    case 6:
        if (1 == Layout_IsMotionStop(&saveMenu->layout))
            SaveMenu_SetState(&saveMenu->state, SaveMenu_Unload_method, 0);
        break;
    }
}
}
