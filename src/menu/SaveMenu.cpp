#include "game/save_menu.h"
#include "game/byte_flag.h"
#include "game/chunk_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/field_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_flag_guard_funcs.h"
#include "game/game_flow_funcs.h"
#include "game/game_state_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_globals.h"
#include "game/menu_indicator_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/option_menu_funcs.h"
#include "game/pak_funcs.h"
#include "game/part_id.h"
#include "game/popup_dialog_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/save_data_funcs.h"
#include "game/save_dialog_funcs.h"
#include "game/save_dialog_task_funcs.h"
#include "game/save_funcs.h"
#include "game/save_menu_funcs.h"
#include "game/save_menu_globals.h"
#include "game/save_menu_state_funcs.h"
#include "game/screen_fx_funcs.h"
#include "game/screen_state.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#include "game/selection_parts.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/state_of.h"
#include "game/state_prop.h"
#include "game/story_flags.h"
#include "game/system_dialog.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/types.h"
#include "game/vec.h"

extern "C" {
extern StateOf<SaveMenuParams> *SaveMenuState_Ctor(StateOf<SaveMenuParams> *s);
extern const char *const g_SaveMenuSelectedParts[5];
extern const char *const g_SaveMenuParts[5];
extern const PartId g_SaveMenuTwoEntryParts[4];
extern const PartId g_SaveMenuPartImages[3];
extern ScreenStateFunc SaveMenu_NoState_method;
extern const ScreenStateFunc SaveMenu_UpdateOpen_method, SaveMenu_Update_method, SaveMenu_LoadPack_method,
    SaveMenu_LoadAssets_method, SaveMenu_Unload_method, SaveMenu_ReleasePack_method, SaveMenu_Finish_method,
    SaveMenu_UpdateClose_method;
extern char s_pack_savemenu[1], s_pack_savemenu_pak[], s_shar_32x32_00_5[1];
extern const char s_interface_save_msg_bin[1], s_stm_cgr_00_00[1], s_font_00_6[1], s_stm_cgr_01_00[1];
}

bool SaveMenu_Open(int kind, int first, int second)
{
    if (!g_SaveMenu) {
        SaveMenu *saveMenu = 0;
        SaveMenu *created = (SaveMenu *)Mem_New(0x2C0);
        if (created) {
            SaveMenu_Ctor(created, kind, first, second);
            saveMenu = created;
        }
        g_SaveMenu = saveMenu;
        g_SaveMenuText.data = 0;
        g_SaveMenuText.size = 0;
    }
    return g_SaveMenu != 0;
}

void SaveMenu_Close(void)
{
    if (g_SaveMenu) {
        g_SaveMenu->done = 1;
        g_SaveMenu = 0;
    }
}

void SaveMenu_Start(void)
{
    if (g_SaveMenu && SaveMenu_IsState(&g_SaveMenu->state, SaveMenu_UpdateOpen_method) && g_SaveMenu->state.phase == 0)
        SaveMenu_SetPhase(&g_SaveMenu->state, 1);
}

int SaveMenu_IsDone(void)
{
    return (*(unsigned int *)&g_SaveMenu) < 1;
}

int SaveMenu_IsReady(void)
{
    if (g_SaveMenu == 0)
        return 0;
    return SaveMenu_IsState(&g_SaveMenu->state, SaveMenu_UpdateOpen_method);
}

SaveMenu *SaveMenu_Ctor(SaveMenu *screen, int kind, int first, int second)
{
    Task_Ctor((Task *)screen, 0);
    screen->vtable = SaveMenu_vtable;
    Layout_Init(&screen->layout);
    Layout_Ctor(&screen->indicator);
    FadeRect_Ctor(&screen->fade, 0xC0000000, 6, 0, 0);
    FileBuf_Ctor(&screen->text);
    SaveMenuState_Ctor((StateOf<SaveMenuParams> *)&screen->state);
    PopupDialog_Ctor(&screen->dialog);
    screen->mode = kind;
    screen->view = 1;
    screen->entryCount = 0;
    screen->finishCallback = 0;
    screen->resumeArea = first;
    screen->resumeEntry = second;
    screen->finished = 0;
    screen->resetsState = 1;
    GameFlagGuard_Ctor((GameFlagGuard *)screen->flagGuard);
    Task_AddChild(g_RootTask, (Task *)screen);
    Task_SetPriority((Task *)screen, 7);
    PopupDialog_SetNoPause(&screen->dialog, 1);
    PopupDialog_SetMode(&screen->dialog, 4);
    PopupDialog_SetLayer(&screen->dialog, 0);
    if (screen->mode == 6) {
        screen->view = 2;
        SaveMenu_SetState(&screen->state, SaveMenu_Update_method, 0);
    } else {
        SaveMenu_SetState(&screen->state, SaveMenu_LoadPack_method, 0);
    }
    if (screen->mode == 4) {
        Field_RunScript(2);
        GameState_Set(1);
    }
    if (SaveMenu_HasTwoEntries(screen))
        screen->view = 0;
    GameFlagGuard_Set((GameFlagGuard *)screen->flagGuard);
    return screen;
}

typedef int code();

void SaveMenu_Dtor(SaveMenu *menu, int flags)
{
    if (menu) {
        menu->vtable = SaveMenu_vtable;
        GameFlagGuard_Restore((unsigned char *)menu->flagGuard);
        if (menu->finishCallback) {
            menu->finishCallback();
            menu->finishCallback = 0;
        }
        GameFlagGuard_Dtor(menu->flagGuard, 2);
        PopupDialog_Dtor(&menu->dialog, 2);
        SaveMenuState_Dtor(&menu->state, 2);
        FileBuf_Dtor((int)&menu->text, 2);
        FadeRect_Dtor(&menu->fade, 2);
        Layout_Dtor(&menu->indicator, 2);
        Layout_Delete(&menu->layout, 2);
        Task_Dtor((Task *)menu, 0);
        if (flags & 1)
            Mem_Free(menu);
    }
}

void SaveMenu_LoadPack(SaveMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Pak_Request(s_pack_savemenu, 0, -1, 0, 0);
        SaveMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            SaveMenu_SetState(&menu->state, SaveMenu_LoadAssets_method, false);
        break;
    }
}

typedef struct MenuFiles {
    const char *layout;
    const char *motion;
    const char *textures;
} MenuFiles;

extern "C" {
extern MenuFiles g_SaveMenuFiles0;
extern MenuFiles g_SaveMenuFiles1;
}

void SaveMenu_LoadAssets(SaveMenu *menu)
{
    int step = menu->state.phase;
    switch (step) {
    case 0: {
        g_SaveMenuText.data = 0;
        g_SaveMenuText.size = 0;
        const char *layout = g_SaveMenuFiles0.layout;
        const char *motion = g_SaveMenuFiles0.motion;
        const char *textures = g_SaveMenuFiles0.textures;
        menu->entryCount = 4;
        if (SaveMenu_HasTwoEntries(menu)) {
            layout = g_SaveMenuFiles1.layout;
            motion = g_SaveMenuFiles1.motion;
            textures = g_SaveMenuFiles1.textures;
            menu->entryCount = 1;
        }
        if (!LayoutRes_Load(layout, 0x405, (int)1) || !ResTable_Add(motion, 0x405) ||
            !TexBank_Load((char *)textures, 0x133, 0)) {
            SaveMenu_SetState(&menu->state, SaveMenu_Unload_method, 0);
        } else {
            SaveMenu_SetPhase(&menu->state, 1);
        }
        break;
    }
    case 1:
        if (!FileRef_Load((int)s_interface_save_msg_bin, (FileRef *)&g_SaveMenuText.data, (int)&g_SaveMenuText.size)) {
            SaveMenu_SetState(&menu->state, SaveMenu_Unload_method, 0);
        } else {
            FileRef_Set((PopupDialog *)((AssetBuffer *)&menu->text), (int)g_SaveMenuText.data, g_SaveMenuText.size);
            SaveMenu_SetState(&menu->state, SaveMenu_UpdateOpen_method, 0);
        }
        break;
    }
}

void SaveMenu_Update(SaveMenu *menu)
{
    int m = menu->view;
    if (m == 1)
        SaveMenu_UpdateMain(menu);
    else if (m == 0)
        SaveMenu_UpdateTwoEntryMain(menu);
    else if (m == 2)
        SaveMenu_UpdateAutoSave(menu);
}

void SaveMenu_UpdateClose(SaveMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Layout_PlayMotion(&menu->layout, 3, 1, 0);
        if (menu->mode == 4) {
            FadeRect_FadeOut(&menu->fade);
        }
        SaveMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&menu->layout)) {
            SaveMenu_SetState(&menu->state, SaveMenu_Unload_method, 0);
        }
        break;
    }
}

void SaveMenu_Unload(SaveMenu *menu)
{
    SaveMenuParams request;
    void *job;
    if (menu->mode == 4) {
        Field_RunScript(0);
        if (menu->resetsState == 1)
            GameState_Set(0);
    }
    request.cursor = menu->params.cursor;
    request.f4 = menu->params.f4;
    request.initialized = 0;
    request.f9.v = 0;
    job = ((char *)&menu->state);
    SaveMenu_SetParam(job, (const SaveMenuParams *)&request);
    MenuIndicator_Release(&menu->indicator);
    Layout_Release(&menu->layout);
    FileRef_Free((FileRef *)((char *)&g_SaveMenuText));
    TexBank_Free(0x133);
    ResTable_Remove(0x405);
    LayoutRes_Unload(0x405);
    SaveMenu_SetState((ScreenState *)job, SaveMenu_ReleasePack_method, 0);
}

void SaveMenu_ReleasePack(SaveMenu *menu)
{
    Pak_Release((int)((&s_pack_savemenu_pak)));
    SaveMenu_SetState(&menu->state, SaveMenu_Finish_method, 0);
}

void SaveMenu_Finish(SaveMenu *menu)
{
    menu->finished = 1;
}

typedef struct Resource {
    char pad[0x48];
    char *task;
} Resource;

void SaveMenu_UpdateAutoSave(SaveMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        SaveMenu_SetPhase(&menu->state, 1);
        SaveDialogTask_Request((SaveDialogTask *)((Resource *)g_SystemDialog)->task, 3);
        break;
    case 1:
        if (!SystemDialog_IsBusy((SystemDialog *)((Resource *)g_SystemDialog))) {
            if (!SaveDialog_GetResult((SaveDialog *)(((Resource *)g_SystemDialog)->task + 0x48), 0))
                Flag_Set(FLAG_AUTO_SAVED, 1);
            SaveMenu_SetPhase(&menu->state, 2);
        }
        break;
    case 2:
        SaveMenu_SetState(&menu->state, SaveMenu_Finish_method, 0);
        break;
    }
}

void SaveMenu_MoveCursorPart(SaveMenu *menu)
{
    Vec4 v;
    int *n = &menu->params.cursor;
    float y = *n * 21.0f;
    v.x = 0.0f;
    v.y = y;
    Layout_SetPartOffsetNamed(&menu->layout, s_shar_32x32_00_5, (const Vec2 *)&v);
}

int SaveMenu_GetDecideMotion(SaveMenu *saveMenu)
{
    int r = 4;
    if (SaveMenu_HasTwoEntries(saveMenu))
        r = 4;
    return r;
}

typedef struct Field {
    char pad[0x50];
    int area;
} Field;

int SaveMenu_CanSaveHere(SaveMenu *menu)
{
    int mode = menu->mode;
    if (mode == 0 || mode == 4) {
        int area = -1;
        Field *field = (Field *)Field_Get();
        if (field) {
            area = field->area;
        }

        switch (area) {
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x6:
        case 0x7:
        case 0x8:
        case 0x9:
        case 0xA:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x1F:
        case 0x23:
        case 0x25:
            return 1;
        case 0xB:
        case 0xC:
        case 0xD:
        case 0xE:
        case 0xF:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x24:
            return 0;
        }
        return 0;
    }
    if (mode == 5) {
        int area = -1;
        Field *field = (Field *)Field_Get();
        if (field) {
            area = field->area;
        }

        switch (area) {
        case 0x3B:
        case 0x3E:
        case 0x3F:
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x49:
        case 0x51:
        case 0x5A:
        case 0x5B:
        case 0x5C:
        case 0x5D:
        case 0x5E:
        case 0x5F:
        case 0x60:
        case 0x61:
        case 0x62:
        case 0x63:
        case 0x64:
        case 0x65:
        case 0x66:
        case 0x67:
        case 0x68:
        case 0x69:
        case 0x6A:
        case 0x6B:
        case 0x6C:
        case 0x6D:
        case 0x6E:
        case 0x6F:
        case 0x70:
        case 0x75:
            return 1;
        }
        return 0;
    }
    return 1;
}

int SaveMenu_HasTwoEntries(SaveMenu *menu)
{
    int two = menu->mode;
    if (two == 1 || two == 2 || two == 3 || two == 5) {
        two = 1;
        return two;
    }
    return 0;
}

struct Menu {
    char p[0x48];
    char *saveTask;
};

inline void Play(SaveMenu *saveMenu, int m, int k)
{
    Layout_PlayMotion(&saveMenu->layout, m, 1, k);
}

inline int Test(SaveMenu *saveMenu, int m)
{
    return Layout_IsMotionStopAt(&saveMenu->layout, m);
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
                Sound_FadeOutStreams(g_Sound, 0x10);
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
            Sound_StopStream(g_Sound);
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
        Sound_FadeOutStreams(g_Sound, 0x10);
        SaveMenu_SetPhase(&menu->state, 13);
        break;
    case 13:
        if (ScreenFx_IsFadeDone()) {
            Sound_StopStream(g_Sound);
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
                SaveDialogTask_Request((SaveDialogTask *)g_SystemDialog->saveDialog, 2);
                Se_Play(SE_CONFIRM);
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
                Se_Play(SE_CONFIRM);
                Save_SetResumePoint(m, saveMenu->resumeArea, saveMenu->resumeEntry);
                SaveDialogTask_Request((SaveDialogTask *)g_SystemDialog->saveDialog, 0);
                SaveData_SetIsClearData(0);
                break;
            }
            }
        } else if (MenuInput_IsCrossPressed(0)) {
            i.initialized = 0;
            SaveMenu_SetState(&saveMenu->state, SaveMenu_UpdateClose_method, 0);
            Se_Play(SE_CANCEL);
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
        if (!SystemDialog_IsBusy(g_SystemDialog)) {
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
        if (!SystemDialog_IsBusy(g_SystemDialog)) {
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

void SaveMenu_StaticInit(void)
{
    g_SaveMenuText.data = 0;
    g_SaveMenuText.size = 0;
}

extern "C" {
StateOf<SaveMenuParams> *SaveMenuState_Ctor(StateOf<SaveMenuParams> *s)
{
    s->state.current = SaveMenu_NoState_method;
    s->state.previous = SaveMenu_NoState_method;
    s->state.phase = 0;
    s->params.cursor = 0;
    s->params.f4 = 0;
    s->params.initialized = 0;
    s->params.f9 = 0;
    return s;
}
}

void SaveMenuState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void SaveMenu_CallState(const void *f, SaveMenu *saveMenu)
{
    if (*((const Fn *)f))
        (((O *)saveMenu)->**((const Fn *)f))();
}

void SaveMenu_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
{
    bool same = state->current == *method;
    bool changed = !same;
    if (force)
        changed = true;
    if (changed) {
        state->previous = state->current;
        state->current = *method;
        state->phase = 0;
    }
}

void SaveMenu_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    SaveMenu_SetStateRef(state, &copy, force);
}

void SaveMenu_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

void SaveMenu_SetParam(void *state, const SaveMenuParams *saveMenuParams)
{
    if (*saveMenuParams != ((StateOf<SaveMenuParams> *)state)->params) {
        SaveMenuParams *params = &((StateOf<SaveMenuParams> *)state)->params;
        *params = *saveMenuParams;
    }
}

bool SaveMenu_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool SaveMenu_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return SaveMenu_StateRefEquals(state, &copy);
}

inline bool IsGray(LayoutColor color)
{
    return color.rgba[0] == 0x96 && color.rgba[1] == 0x96 && color.rgba[2] == 0x96;
}

void SaveMenu_Draw(SaveMenu *menu)
{
    if (menu->mode == 4)
        FadeRect_Draw(&menu->fade);
    int *sel = &menu->params.cursor;
    unsigned int i = 0;
    while (i <= 4) {
        if (i == *sel) {
            const char *name = g_SaveMenuSelectedParts[i];
            LayoutColor c = Layout_GetPartColorNamed(&menu->layout, name);
            if (!(c.rgba[0] == 0x96 && c.rgba[1] == 0x96 && c.rgba[2] == 0x96)) {
                c.rgba[0] = 0xD;
                c.rgba[1] = 0x30;
                c.rgba[2] = 0x48;
                Layout_SetPartColorNamed(&menu->layout, name, c);
            }
            break;
        }
        ++i;
    }
    for (unsigned int i = 0; i <= 4; ++i) {
        if (i == *sel) {
            const char *name = g_SaveMenuParts[i];
            LayoutColor c = Layout_GetPartColorNamed(&menu->layout, name);
            if (!(c.rgba[0] == 0x96 && c.rgba[1] == 0x96 && c.rgba[2] == 0x96)) {
                c.rgba[0] = 0xD;
                c.rgba[1] = 0x30;
                c.rgba[2] = 0x48;
                Layout_SetPartColorNamed(&menu->layout, name, c);
            }
            break;
        }
    }
    Layout_Draw(&menu->layout);
    PopupDialog_Draw(&menu->dialog);
    Layout_SetPriority(&menu->indicator, 0xE);
    Layout_SetLayer(&menu->indicator, Layout_GetLayer(&menu->layout));
    MenuIndicator_Draw(&menu->indicator);
    if (g_SystemDialog && !SystemDialog_IsBusy(g_SystemDialog)) {
        int k = *sel;
        Vec2A p;
        LayoutColor c =
            Layout_GetPartRgbOverride(&menu->layout, Layout_FindPart((Layout *)(&menu->layout), s_stm_cgr_00_00));
        if (c.rgba[0] == 0x96 && c.rgba[1] == 0x96 && c.rgba[2] == 0x96 && k == 0)
            k = 5;
        if (SaveMenu_HasTwoEntries(menu) && k == 1)
            k = 2;
        const char *text = (const char *)Chunk_Find(((char *)&menu->text), k);
        p.y = 0;
        p.x = -g_LayoutTextOffsetY;
        Vec2A *pPtr = &p;
        Layout_DrawTextNamed(
            &menu->layout, s_font_00_6, (const Vec2 *)&g_LayoutTextScale, text, (const Vec2 *)pPtr, 0, 3, -1, false);
    }
}

void SaveMenu_UpdateOpen(SaveMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        if (menu->mode)
            SaveMenu_Start();
        break;
    case 1:
        Layout_Setup(&menu->layout, 0x405, 0x405, 0x133, 1, 1);
        Layout_SetFlags(&menu->layout, (unsigned int)g_LayoutUseKeyOffsets);
        Layout_SetPartPriorityNamed(&menu->layout, g_MenuCursorPart, 0xE);
        if (SaveMenu_HasTwoEntries(menu)) {
            for (unsigned int i = 0; i < 4; i++)
                Layout_SetPartNamed(&menu->layout, g_SaveMenuTwoEntryParts[i].name, g_SaveMenuTwoEntryParts[i].id);
        } else {
            for (unsigned int i = 0; i < 3; i++)
                Layout_SetPartNamed(&menu->layout, g_SaveMenuPartImages[i].name, g_SaveMenuPartImages[i].id);
        }
        if (menu->mode == 2 || menu->mode == 3 || menu->mode == 4)
            Layout_SetLayer(&menu->layout, 1);
        if (menu->mode == 4) {
            PopupDialog_SetLayer(&menu->dialog, Layout_GetLayer(&menu->layout));
            Se_Play(0);
            FadeRect_FadeIn(&menu->fade);
            FadeRect_SetDuration(&menu->fade, Layout_GetLayer(&menu->layout));
        }
        if (!SaveMenu_CanSaveHere(menu)) {
            LayoutColor c;
            c.word = 0xFF969696;
            int part = Layout_FindPart(&menu->layout, s_stm_cgr_00_00);

            Layout_OverridePartRgb(&menu->layout, part, c);
            Layout_OverridePartRgb(&menu->layout, Layout_FindPart(&menu->layout, s_stm_cgr_01_00), c);
        }
        Layout_PlayMotion(&menu->layout, 0, 1, 0);
        MenuIndicator_Init(&menu->indicator);
        Layout_SetPriority(&menu->indicator, 0xE);
        Layout_SetLayer(&menu->indicator, Layout_GetLayer(&menu->layout));
        SaveMenu_SetPhase(&menu->state, 2);
        break;
    case 2:
        if (Layout_IsMotionStop(&menu->layout) == 1)
            SaveMenu_SetState(&menu->state, SaveMenu_Update_method, 0);
        break;
    }
}
