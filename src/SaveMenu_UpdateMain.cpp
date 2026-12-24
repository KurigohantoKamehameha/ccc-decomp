#include "game/screen_state.h"
#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/save.h"
#include "game/save_menu.h"
#include "game/chunk_funcs.h"
#include "game/field_funcs.h"
#include "game/game_flow_funcs.h"
#include "game/game_state_funcs.h"
#include "game/layout_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/option_menu_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/save_data_funcs.h"
#include "game/save_dialog_funcs.h"
#include "game/save_dialog_task_funcs.h"
#include "game/save_funcs.h"
#include "game/save_menu_funcs.h"
#include "game/screen_fx_funcs.h"
#include "game/se_funcs.h"
#include "game/sound_funcs.h"
#include "game/system_dialog_funcs.h"
#include "game/layout_globals.h"
#include "game/sound_globals.h"
#include "game/system_dialog_globals.h"
#include "game/se_ids.h"
extern "C" {
struct Menu {
    char p[0x48];
    char *saveTask;
};

extern const ScreenStateFunc SaveMenu_UpdateClose_method;
extern const ScreenStateFunc SaveMenu_Unload_method;
}

inline void Play(SaveMenu *s, int m, int k)
{
    Layout_PlayMotion(&s->layout, m, 1, k);
}

inline int Test(SaveMenu *s, int m)
{
    return Layout_IsMotionStopAt(&s->layout, m);
}

void SaveMenu_UpdateMain(SaveMenu *menu)
{
    switch (menu->state.phase) {
    case 0: {
        SaveMenuParams r = menu->params;
        r.initialized = 1;
        SaveMenu_SetParam(&menu->state, &r);
        SaveMenu_MoveCursorPart(menu);
        SaveMenu_SetPhase(&menu->state, 1);
        break;
    }
    case 1: {
        SaveMenuParams r = menu->params;
        if (MenuInput_IsCirclePressed(-1)) {
            switch (r.cursor) {
            case 0:
                if (SaveMenu_CanSaveHere(menu)) {
                    SaveMenu_SetPhase(&menu->state, 2);
                    int m = 1;
                    if (menu->mode == 2)
                        m = 0;
                    else if (menu->mode == 3) {
                        m = 2;
                        SaveData_SetIsClearData(1);
                    }
                    Layout_PlayMotion(&menu->layout, SaveMenu_GetDecideMotion(menu), 1, 0);
                    Save_SetResumePoint(m, menu->resumeArea, menu->resumeEntry);
                    SaveDialogTask_Request((SaveDialogTask *)((Menu *)g_SystemDialog)->saveTask, 0);
                    SaveData_SetIsClearData(0);
                    Se_Play(SE_CONFIRM);
                } else {
                    Se_Play(SE_REFUSED);
                }
                break;
            case 1:
                Play(menu, SaveMenu_GetDecideMotion(menu), 0);
                SaveMenu_SetPhase(&menu->state, 4);
                SaveDialogTask_Request((SaveDialogTask *)((Menu *)g_SystemDialog)->saveTask, 1);
                Se_Play(SE_CONFIRM);
                break;
            case 2:
                Play(menu, SaveMenu_GetDecideMotion(menu), 0);
                SaveMenu_SetPhase(&menu->state, 8);
                SaveDialogTask_Request((SaveDialogTask *)((Menu *)g_SystemDialog)->saveTask, 2);
                Se_Play(SE_CONFIRM);
                break;
            case 3:
                SaveMenu_SetPhase(&menu->state, 14);
                Se_Play(SE_CONFIRM);
                break;
            case 4:
                SaveMenu_SetPhase(&menu->state, 10);
                Se_Play(SE_CONFIRM);
                break;
            }
        } else if (MenuInput_IsCrossPressed(0)) {
            r.initialized = 0;
            SaveMenu_SetState(&menu->state, SaveMenu_UpdateClose_method, 0);
            Se_Play(SE_CANCEL);
        } else {
            int old = r.cursor;
            int k = MenuInput_SelectUpDownWrap((Selection *)&r.cursor, menu->entryCount, 0);
            if (old != r.cursor) {
                if (k == 1)
                    Layout_PlayMotion(&menu->layout, 2, 1, 0);
                else if (k == 2)
                    Layout_PlayMotion(&menu->layout, 1, 1, 0);
            }
        }
        SaveMenu_SetParam(&menu->state, &r);
        SaveMenu_MoveCursorPart(menu);
        break;
    }
    case 2:
        if (!SystemDialog_IsBusy((SystemDialog *)((Menu *)g_SystemDialog))) {
            Play(menu, SaveMenu_GetDecideMotion(menu), 1);
            SaveMenu_SetPhase(&menu->state, 3);
        }
        break;
    case 3:
        if (Test(menu, SaveMenu_GetDecideMotion(menu)) == 1)
            SaveMenu_SetPhase(&menu->state, 1);
        break;
    case 4:
        if (!SystemDialog_IsBusy((SystemDialog *)((Menu *)g_SystemDialog))) {
            if (!SaveDialog_GetResult((SaveDialog *)(((Menu *)g_SystemDialog)->saveTask + 0x48), 0)) {
                ScreenFx_StartFade(0, 0xFF000000, 0x10, 0);
                Sound_FadeOutStreams((Sound *)g_Sound, 0x10);
                SaveMenu_SetPhase(&menu->state, 6);
            } else {
                Play(menu, SaveMenu_GetDecideMotion(menu), 1);
                SaveMenu_SetPhase(&menu->state, 5);
            }
        }
        break;
    case 5:
        if (Layout_IsMotionStop(&menu->layout))
            SaveMenu_SetPhase(&menu->state, 1);
        break;
    case 6:
        if (ScreenFx_IsFadeDone()) {
            Sound_StopStream((Sound *)g_Sound);
            MainMenu_ResetAndReleaseEquip();
            Save_LoadFromDialog();
            Field_RequestArea(g_GameState.nextArea, g_GameState.entryPoint);
            SaveMenu_SetPhase(&menu->state, 7);
        }
        break;
    case 7: {
        bool ok = false;
        if (menu->mode == 4) {
            ok = true;
            menu->resetsState = 0;
        } else if (!MainMenu_IsSaveFinished()) {
            ok = true;
        }
        if (ok == true) {
            menu->finishCallback = GameState_SetLoadFlag;
            SaveMenu_SetState(&menu->state, SaveMenu_Unload_method, 0);
        }
        break;
    }
    case 8:
        if (!SystemDialog_IsBusy((SystemDialog *)((Menu *)g_SystemDialog))) {
            Play(menu, SaveMenu_GetDecideMotion(menu), 1);
            SaveMenu_SetPhase(&menu->state, 9);
        }
        break;
    case 9:
        if (Layout_IsMotionStop(&menu->layout))
            SaveMenu_SetPhase(&menu->state, 1);
        break;
    case 10:
        PopupDialog_SetText(&menu->dialog, (const char *)Chunk_Find(&menu->text, 11), 0);
        SaveMenu_SetPhase(&menu->state, 11);
        break;
    case 11:
        if (!PopupDialog_IsOpen(&menu->dialog)) {
            if (menu->dialog.choice == 0)
                SaveMenu_SetPhase(&menu->state, 12);
            else if (menu->dialog.choice == 1)
                SaveMenu_SetPhase(&menu->state, 1);
        }
        break;
    case 12:
        menu->resetsState = 0;
        ScreenFx_StartFade(0, 0xFF000000, 0x10, Layout_GetLayer(&menu->layout));
        Sound_FadeOutStreams((Sound *)g_Sound, 0x10);
        SaveMenu_SetPhase(&menu->state, 13);
        break;
    case 13:
        if (ScreenFx_IsFadeDone()) {
            Sound_StopStream((Sound *)g_Sound);
            MainMenu_ResetAndReleaseEquip();
            GameFlow_RequestNext((GameFlow *)GameFlow_Get());
            bool ok = false;
            if (menu->mode == 4)
                ok = true;
            else if (!MainMenu_IsSaveFinished())
                ok = true;
            if (ok == true) {
                menu->finishCallback = GameState_SetTitleFlag;
                SaveMenu_SetState(&menu->state, SaveMenu_Unload_method, 0);
            }
        }
        break;
    case 14:
        if (OptionMenu_Open(Layout_GetLayer(&menu->layout)) == 1) {
            Layout_SetFlags(&menu->indicator, g_LayoutHidden);
            Layout_PlayMotion(&menu->layout, 3, 1, 0);
            SaveMenu_SetPhase(&menu->state, 15);
        } else {
            SaveMenu_SetPhase(&menu->state, 1);
        }
        break;
    case 15:
        if (OptionMenu_IsReady() == 1 && Layout_IsMotionStop(&menu->layout)) {
            OptionMenu_Start();
            SaveMenu_SetPhase(&menu->state, 16);
        }
        break;
    case 16:
        if (OptionMenu_IsDone() == 1)
            SaveMenu_SetPhase(&menu->state, 17);
        break;
    case 17:
        Layout_ResetParts(&menu->layout);
        Layout_PlayMotion(&menu->layout, 0, 1, 0);
        SaveMenu_SetPhase(&menu->state, 18);
        break;
    case 18:
        if (Layout_IsMotionStop(&menu->layout)) {
            Layout_ClearFlags(&menu->indicator, g_LayoutHidden);
            SaveMenu_SetPhase(&menu->state, 1);
        }
        break;
    case 19:
        if (Layout_IsMotionStop(&menu->layout) == 1)
            SaveMenu_SetState(&menu->state, SaveMenu_Unload_method, 0);
        break;
    }
}
