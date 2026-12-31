#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/force_inline.h"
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
#include "game/save_dialog_task.h"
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
#ifdef CCC_PORT
#include "../dialog/small_picture.h"
#include "wide.h"
#endif

extern "C" {
extern StateOf<SaveMenuParams> *SaveMenuState_Ctor(StateOf<SaveMenuParams> *s);
extern REF(const char) const g_SaveMenuSelectedParts[5];
extern REF(const char) const g_SaveMenuParts[5];
extern const PartId g_SaveMenuTwoEntryParts[4];
extern const PartId g_SaveMenuPartImages[3];
extern ScreenStateFunc SaveMenu_NoState_method;
extern const ScreenStateFunc SaveMenu_UpdateOpen_method, SaveMenu_Update_method, SaveMenu_LoadPack_method,
    SaveMenu_LoadAssets_method, SaveMenu_Unload_method, SaveMenu_ReleasePack_method, SaveMenu_Finish_method,
    SaveMenu_UpdateClose_method;
extern char s_pack_savemenu[UNSIZED], s_pack_savemenu_pak[], s_shar_32x32_00_5[UNSIZED];
extern const char s_interface_save_msg_bin[UNSIZED], s_stm_cgr_00_00[UNSIZED], s_font_00_6[UNSIZED],
    s_stm_cgr_01_00[UNSIZED];
}

bool SaveMenu_Open(int kind, int resumeArea, int resumeEntry)
{
#ifdef CCC_PORT
    // The main menu has asked for a picture before it covered the place.
    if (kind)
        SmallPicture_Request();
#endif
    if (!g_SaveMenu) {
        SaveMenu *saveMenu = 0;
        SaveMenu *created = (SaveMenu *)Mem_New(0x2C0);
        if (created) {
            SaveMenu_Ctor(created, kind, resumeArea, resumeEntry);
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

SaveMenu *SaveMenu_Ctor(SaveMenu *menu, int kind, int resumeArea, int resumeEntry)
{
    Task_Ctor((Task *)menu, 0);
    menu->vtable = SaveMenu_vtable;
    Layout_Init(&menu->layout);
    Layout_Ctor(&menu->indicator);
    FadeRect_Ctor(&menu->fade, 0xC0000000, 6, 0, 0);
    FileBuf_Ctor(&menu->text);
    SaveMenuState_Ctor((StateOf<SaveMenuParams> *)&menu->state);
    PopupDialog_Ctor(&menu->dialog);
    menu->mode = kind;
    menu->view = 1;
    menu->entryCount = 0;
    menu->finishCallback = 0;
    menu->resumeArea = resumeArea;
    menu->resumeEntry = resumeEntry;
    menu->finished = 0;
    menu->resetsState = 1;
    GameFlagGuard_Ctor((GameFlagGuard *)menu->flagGuard);
    Task_AddChild(g_RootTask, (Task *)menu);
    Task_SetPriority((Task *)menu, 7);
    PopupDialog_SetNoPause(&menu->dialog, 1);
    PopupDialog_SetMode(&menu->dialog, 4);
    PopupDialog_SetLayer(&menu->dialog, 0);
    if (menu->mode == 6) {
        menu->view = 2;
        SaveMenu_SetState(&menu->state, SaveMenu_Update_method, 0);
    } else {
        SaveMenu_SetState(&menu->state, SaveMenu_LoadPack_method, 0);
    }
    if (menu->mode == 4) {
        Field_RunScript(2);
        GameState_Set(1);
    }
    if (SaveMenu_HasTwoEntries(menu))
        menu->view = 0;
    GameFlagGuard_Set((GameFlagGuard *)menu->flagGuard);
    return menu;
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
        FileBuf_Dtor((Addr)&menu->text, 2);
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
    REF(const char) layout;
    REF(const char) motion;
    REF(const char) textures;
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
        if (!FileRef_Load(
                (Addr)s_interface_save_msg_bin, (FileRef *)&g_SaveMenuText.data, (Addr)&g_SaveMenuText.size)) {
            SaveMenu_SetState(&menu->state, SaveMenu_Unload_method, 0);
        } else {
            FileRef_Set((PopupDialog *)((AssetBuffer *)&menu->text), (Addr)g_SaveMenuText.data, g_SaveMenuText.size);
            SaveMenu_SetState(&menu->state, SaveMenu_UpdateOpen_method, 0);
        }
        break;
    }
}

void SaveMenu_Update(SaveMenu *menu)
{
    int view = menu->view;
    if (view == 1)
        SaveMenu_UpdateMain(menu);
    else if (view == 0)
        SaveMenu_UpdateTwoEntryMain(menu);
    else if (view == 2)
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
    SaveMenuParams next;
    void *state;
    if (menu->mode == 4) {
        Field_RunScript(0);
        if (menu->resetsState == 1)
            GameState_Set(0);
    }
    next.cursor = menu->params.cursor;
    next.f4 = menu->params.f4;
    next.initialized = 0;
    next.f9.v = 0;
    state = &menu->state;
    SaveMenu_SetParam(state, &next);
    MenuIndicator_Release(&menu->indicator);
    Layout_Release(&menu->layout);
    FileRef_Free((FileRef *)&g_SaveMenuText);
    TexBank_Free(0x133);
    ResTable_Remove(0x405);
    LayoutRes_Unload(0x405);
    SaveMenu_SetState((ScreenState *)state, SaveMenu_ReleasePack_method, 0);
}

void SaveMenu_ReleasePack(SaveMenu *menu)
{
    Pak_Release((Addr)(&s_pack_savemenu_pak));
    SaveMenu_SetState(&menu->state, SaveMenu_Finish_method, 0);
}

void SaveMenu_Finish(SaveMenu *menu)
{
    menu->finished = 1;
}

void SaveMenu_UpdateAutoSave(SaveMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        SaveMenu_SetPhase(&menu->state, 1);
        SaveDialogTask_Request(g_SystemDialog->saveDialog, 3);
        break;
    case 1:
        if (!SystemDialog_IsBusy(g_SystemDialog)) {
            if (!SaveDialog_GetResult(&g_SystemDialog->saveDialog->dialog, 0))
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
    int *cursor = &menu->params.cursor;
    float y = *cursor * 21.0f;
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

inline void Play(SaveMenu *saveMenu, int motion, int reversed)
{
    Layout_PlayMotion(&saveMenu->layout, motion, 1, reversed);
}

inline int Test(SaveMenu *saveMenu, int m)
{
    return Layout_IsMotionStopAt(&saveMenu->layout, m);
}

FORCE_INLINE void HandleSaveMenuInput(SaveMenu *menu)
{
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
                SaveDialogTask_Request(g_SystemDialog->saveDialog, 0);
                SaveData_SetIsClearData(0);
                Se_Play(SE_CONFIRM);
            } else {
                Se_Play(SE_REFUSED);
            }
            break;
        case 1:
            Play(menu, SaveMenu_GetDecideMotion(menu), 0);
            SaveMenu_SetPhase(&menu->state, 4);
            SaveDialogTask_Request(g_SystemDialog->saveDialog, 1);
            Se_Play(SE_CONFIRM);
            break;
        case 2:
            Play(menu, SaveMenu_GetDecideMotion(menu), 0);
            SaveMenu_SetPhase(&menu->state, 8);
            SaveDialogTask_Request(g_SystemDialog->saveDialog, 2);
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
        int moved = MenuInput_SelectUpDownWrap((Selection *)&r.cursor, menu->entryCount, 0);
        if (old != r.cursor) {
            if (moved == 1)
                Layout_PlayMotion(&menu->layout, 2, 1, 0);
            else if (moved == 2)
                Layout_PlayMotion(&menu->layout, 1, 1, 0);
        }
    }
    SaveMenu_SetParam(&menu->state, &r);
    SaveMenu_MoveCursorPart(menu);
}

static inline void ReturnToTitle(SaveMenu *menu)
{
    if (ScreenFx_IsFadeDone()) {
        Sound_StopEffects(g_Sound);
        MainMenu_ResetAndReleaseEquip();
        GameFlow_RequestNext((GameFlow *)GameFlow_Get());
        bool canLeave = false;
        if (menu->mode == 4)
            canLeave = true;
        else if (!MainMenu_IsSaveFinished())
            canLeave = true;
        if (canLeave == true) {
            menu->finishCallback = GameState_SetTitleFlag;
            SaveMenu_SetState(&menu->state, SaveMenu_Unload_method, 0);
        }
    }
}

static inline void FinishAfterLoad(SaveMenu *menu)
{
    bool canLeave = false;
    if (menu->mode == 4) {
        canLeave = true;
        menu->resetsState = 0;
    } else if (!MainMenu_IsSaveFinished()) {
        canLeave = true;
    }
    if (canLeave == true) {
        menu->finishCallback = GameState_SetLoadFlag;
        SaveMenu_SetState(&menu->state, SaveMenu_Unload_method, 0);
    }
}

static inline void WaitForSaveDialog(SaveMenu *menu)
{
    if (!SystemDialog_IsBusy(g_SystemDialog)) {
        if (!SaveDialog_GetResult(&g_SystemDialog->saveDialog->dialog, 0)) {
            ScreenFx_StartFade(0, 0xFF000000, 0x10, 0);
            Sound_FadeOutStreams(g_Sound, 0x10);
            SaveMenu_SetPhase(&menu->state, 6);
        } else {
            Play(menu, SaveMenu_GetDecideMotion(menu), 1);
            SaveMenu_SetPhase(&menu->state, 5);
        }
    }
}

static inline void OpenOptions(SaveMenu *menu)
{
    if (OptionMenu_Open(Layout_GetLayer(&menu->layout)) == 1) {
        Layout_SetFlags(&menu->indicator, g_LayoutHidden);
        Layout_PlayMotion(&menu->layout, 3, 1, 0);
        SaveMenu_SetPhase(&menu->state, 15);
    } else {
        SaveMenu_SetPhase(&menu->state, 1);
    }
}

static inline void WaitForTitleAnswer(SaveMenu *menu)
{
    if (!PopupDialog_IsOpen(&menu->dialog)) {
        if (menu->dialog.choice == 0)
            SaveMenu_SetPhase(&menu->state, 12);
        else if (menu->dialog.choice == 1)
            SaveMenu_SetPhase(&menu->state, 1);
    }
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
        HandleSaveMenuInput(menu);
        break;
    }
    case 2:
        if (!SystemDialog_IsBusy(g_SystemDialog)) {
            Play(menu, SaveMenu_GetDecideMotion(menu), 1);
            SaveMenu_SetPhase(&menu->state, 3);
        }
        break;
    case 3:
        if (Test(menu, SaveMenu_GetDecideMotion(menu)) == 1)
            SaveMenu_SetPhase(&menu->state, 1);
        break;
    case 4:
        WaitForSaveDialog(menu);
        break;
    case 5:
        if (Layout_IsMotionStop(&menu->layout))
            SaveMenu_SetPhase(&menu->state, 1);
        break;
    case 6:
        if (ScreenFx_IsFadeDone()) {
            Sound_StopEffects(g_Sound);
            MainMenu_ResetAndReleaseEquip();
            Save_LoadFromDialog();
            Field_RequestArea(g_GameState.nextArea, g_GameState.entryPoint);
            SaveMenu_SetPhase(&menu->state, 7);
        }
        break;
    case 7: {
        FinishAfterLoad(menu);
        break;
    }
    case 8:
        if (!SystemDialog_IsBusy(g_SystemDialog)) {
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
        WaitForTitleAnswer(menu);
        break;
    case 12:
        menu->resetsState = 0;
        ScreenFx_StartFade(0, 0xFF000000, 0x10, Layout_GetLayer(&menu->layout));
        Sound_FadeOutStreams(g_Sound, 0x10);
        SaveMenu_SetPhase(&menu->state, 13);
        break;
    case 13:
        ReturnToTitle(menu);
        break;
    case 14:
        OpenOptions(menu);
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
    int finalMotion = 0;
    switch (saveMenu->state.phase) {
    case 0: {
        SaveMenuParams params = saveMenu->params;
        params.initialized = 1;
        SaveMenu_SetParam(&saveMenu->state, &params);
        SaveMenu_MoveCursorPart(saveMenu);
        SaveMenu_SetPhase(&saveMenu->state, 1);
        break;
    }
    case 1: {
        SaveMenuParams params = saveMenu->params;
        if (MenuInput_IsCirclePressed(-1)) {
            switch (params.cursor) {
            case 1: {
                int cancelMotion = SaveMenu_GetDecideMotion(saveMenu);
                Layout_PlayMotion(&saveMenu->layout, cancelMotion, 1, 0);
                SaveMenu_SetPhase(&saveMenu->state, 4);
                SaveDialogTask_Request(g_SystemDialog->saveDialog, 2);
                Se_Play(SE_CONFIRM);
                break;
            }
            case 0: {
                SaveMenu_SetPhase(&saveMenu->state, 2);
                int mode = saveMenu->mode;
                int resumeKind = 1;
                int usedClearMode = 3;
                if (2 == mode)
                    resumeKind = 0;
                else if (usedClearMode == mode) {
                    int clearKind = 2;
                    resumeKind = clearKind;
                    SaveData_SetIsClearData(1);
                }
                int saveMotion = SaveMenu_GetDecideMotion(saveMenu);
                Layout_PlayMotion(&saveMenu->layout, saveMotion, 1, 0);
                Se_Play(SE_CONFIRM);
                Save_SetResumePoint(resumeKind, saveMenu->resumeArea, saveMenu->resumeEntry);
                SaveDialogTask_Request(g_SystemDialog->saveDialog, 0);
                SaveData_SetIsClearData(0);
                break;
            }
            }
        } else if (MenuInput_IsCrossPressed(0)) {
            params.initialized = 0;
            SaveMenu_SetState(&saveMenu->state, SaveMenu_UpdateClose_method, 0);
            Se_Play(SE_CANCEL);
        } else if (MenuInput_SelectUpDownWrap((Selection *)&params, saveMenu->entryCount, 0)) {
            if (0 == params.cursor) {
                Layout_PlayMotion(&saveMenu->layout, 2, 1, 0);
                Layout_ResetParts(&saveMenu->layout);
            } else if (params.cursor == 1) {
                Layout_PlayMotion(&saveMenu->layout, 1, 1, 0);
                Layout_ResetParts(&saveMenu->layout);
            }
        }
        SaveMenu_SetParam(&saveMenu->state, &params);
        SaveMenu_MoveCursorPart(saveMenu);
        break;
    }
    case 2:
        if (!SystemDialog_IsBusy(g_SystemDialog)) {
            int backMotion = SaveMenu_GetDecideMotion(saveMenu);
            Layout_PlayMotion(&saveMenu->layout, backMotion, 1, 1);
            SaveMenu_SetPhase(&saveMenu->state, 3);
        }
        break;
    case 3: {
        finalMotion = SaveMenu_GetDecideMotion(saveMenu);
        if (Layout_IsMotionStopAt(&saveMenu->layout, finalMotion) == 1)
            SaveMenu_SetPhase(&saveMenu->state, 1);
    } break;
    case 4:
        if (!SystemDialog_IsBusy(g_SystemDialog)) {
            int closeMotion = SaveMenu_GetDecideMotion(saveMenu);
            Layout_PlayMotion(&saveMenu->layout, closeMotion, 1, 1);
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
StateOf<SaveMenuParams> *SaveMenuState_Ctor(StateOf<SaveMenuParams> *owner)
{
    owner->state.current = SaveMenu_NoState_method;
    owner->state.previous = SaveMenu_NoState_method;
    owner->state.phase = 0;
    owner->params.cursor = 0;
    owner->params.f4 = 0;
    owner->params.initialized = 0;
    owner->params.f9 = 0;
    return owner;
}
}

void SaveMenuState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void SaveMenu_CallState(const void *state, SaveMenu *saveMenu)
{
    if (HAS_METHOD(state))
        CALL_METHOD(((O *)saveMenu), state);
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

void SaveMenu_SetPhase(ScreenState *screenState, int phase)
{
    screenState->phase = phase;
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

void SaveMenu_Draw(SaveMenu *menu)
{
#ifdef CCC_PORT
    WidePlace page(LABEL_MENU);
#endif
    if (menu->mode == 4)
        FadeRect_Draw(&menu->fade);
    int *sel = &menu->params.cursor;
    unsigned int i = 0;
    while (i <= 4) {
        if (i == *sel) {
            const char *name = g_SaveMenuSelectedParts[i];
            LayoutColor color = Layout_GetPartColorNamed(&menu->layout, name);
            if (!(color.rgba[0] == 0x96 && color.rgba[1] == 0x96 && color.rgba[2] == 0x96)) {
                color.rgba[0] = 0xD;
                color.rgba[1] = 0x30;
                color.rgba[2] = 0x48;
                Layout_SetPartColorNamed(&menu->layout, name, color);
            }
            break;
        }
        ++i;
    }
    for (unsigned int i = 0; i <= 4; ++i) {
        if (i == *sel) {
            const char *name = g_SaveMenuParts[i];
            LayoutColor color = Layout_GetPartColorNamed(&menu->layout, name);
            if (!(color.rgba[0] == 0x96 && color.rgba[1] == 0x96 && color.rgba[2] == 0x96)) {
                color.rgba[0] = 0xD;
                color.rgba[1] = 0x30;
                color.rgba[2] = 0x48;
                Layout_SetPartColorNamed(&menu->layout, name, color);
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
        LayoutColor color = Layout_GetPartRgbOverride(&menu->layout, Layout_FindPart(&menu->layout, s_stm_cgr_00_00));
        if (color.rgba[0] == 0x96 && color.rgba[1] == 0x96 && color.rgba[2] == 0x96 && k == 0)
            k = 5;
        if (SaveMenu_HasTwoEntries(menu) && k == 1)
            k = 2;
        const char *text = (const char *)Chunk_Find(&menu->text, k);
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
            LayoutColor color;
            color.word = 0xFF969696;
            Addr part = Layout_FindPart(&menu->layout, s_stm_cgr_00_00);

            Layout_OverridePartRgb(&menu->layout, part, color);
            Layout_OverridePartRgb(&menu->layout, Layout_FindPart(&menu->layout, s_stm_cgr_01_00), color);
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
