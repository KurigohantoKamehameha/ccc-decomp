#include "quick_save.h"
#include "turn.h"

#include "game/actor_funcs.h"
#include "game/chara_pack_entry_globals.h"
#include "game/field_funcs.h"
#include "game/game_state_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/save.h"
#include "game/save_data_funcs.h"
#include "game/save_funcs.h"
#include "game/save_globals.h"
#include "game/save_menu.h"
#include "game/save_menu_funcs.h"
#include "game/screen_fx_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/vfpu_funcs.h"

#include "../dialog/notice.h"
#include "../dialog/save_file.h"
#include "../dialog/small_picture.h"
#include "../settings.h"

#include <string.h>

static const int SAVE_SIZE = 0x67410;
// The number in front of the save is always 0.
static const int HEAD_SIZE = 8;
static const int NO_AREA = -1;
// In steps
static const int FADE_TIME = 16;
static const int WAIT_FOR_AUTOSAVE = 30;
// Two of the kinds of save menu: the one of the main menu, and the one of a save point in a dungeon
static const int KIND_MAIN_MENU = 0;
static const int KIND_SAVE_POINT = 5;

static const char *const s_Autosaved[LANGUAGE_COUNT] = {"オートセーブ", "Autosaved", "已自动存档"};
static const char *const s_Saved[LANGUAGE_COUNT] = {"クイックセーブしました", "Quick save done", "已快速存档"};
static const char *const s_NotHere[LANGUAGE_COUNT] = {"ここではセーブできません", "Saving is not possible here", "此处无法存档"};
static const char *const s_Failed[LANGUAGE_COUNT] = {"セーブできませんでした", "Could not save", "存档失败"};
static const char *const s_NoSave[LANGUAGE_COUNT] = {"クイックセーブがありません", "There is no quick save", "没有快速存档"};

static unsigned long long s_Buffer[(HEAD_SIZE + SAVE_SIZE) / 8];
static SaveInfo s_Info;
static const char *s_Pending;
static int s_SavedArea = NO_AREA;
static int s_NewArea = NO_AREA;
static int s_FreeSteps;
static bool s_WasLoaded;
static bool s_IsLoading;

static bool CanSaveHere(void)
{
    SaveMenu menu;
    menu.mode = KIND_MAIN_MENU;
    if (SaveMenu_CanSaveHere(&menu))
        return true;
    menu.mode = KIND_SAVE_POINT;
    return SaveMenu_CanSaveHere(&menu) != 0;
}

// What is saved is this moment.
static void TakeMoment()
{
    const int flags = g_Save.startFlags;
    const float x = g_ResumePosX, y = g_PartnerResumeY, z = g_ResumePosZ;
    const int hasResumePoint = g_HasResumePoint;
    memset(&s_Info, 0, sizeof(s_Info));
    Save_SetResumePoint(RESUME_AT_POSITION, NO_AREA, 0);
    sceVfpuMemcpy((unsigned int *)s_Buffer + HEAD_SIZE / 4, (const unsigned int *)&g_Save, SAVE_SIZE);
    // The game goes on, so it must not find a place to resume at.
    g_Save.startFlags = flags;
    g_ResumePosX = x;
    g_PartnerResumeY = y;
    g_ResumePosZ = z;
    g_HasResumePoint = hasResumePoint;
    SaveData_FormatTitle(0, s_Info.title, (char *)s_Buffer + HEAD_SIZE);
    SaveData_FormatDetail(0, s_Info.detail, (Save *)((char *)s_Buffer + HEAD_SIZE));
    Platform_GetLocalDate(&s_Info.date);
}

// The file is written as soon as the small picture is there.
static void Prepare(const char *slot)
{
    TakeMoment();
    s_Pending = slot;
    SmallPicture_Request();
}

static void Write()
{
    Turn_Save(s_Buffer);
    const bool isDone = SaveFile_Write(SAVE_GAME, s_Pending, &s_Info, s_Buffer, sizeof(s_Buffer), SmallPicture_Get()) != 0;
    const bool isAuto = strcmp(s_Pending, SAVE_SLOT_AUTO) == 0;
    Notice_Show(!isDone ? s_Failed : isAuto ? s_Autosaved : s_Saved);
    s_Pending = 0;
}

static void StartLoading(void)
{
    if (!SaveFile_Read(SAVE_GAME, SAVE_SLOT_QUICK, s_Buffer, sizeof(s_Buffer))) {
        Notice_Show(s_NoSave);
        return;
    }
    s_IsLoading = true;
    GameState_Set(1);
    ScreenFx_StartFade(0, 0xFF000000, FADE_TIME, 0);
    Sound_FadeOutStreams(g_Sound, FADE_TIME);
}

static void UseBuffer()
{
    Turn_Save(s_Buffer);
    // Not memcpy, because the type of g_Save only covers its known first part.
    sceVfpuMemcpy((unsigned int *)&g_Save, (const unsigned int *)s_Buffer + HEAD_SIZE / 4, SAVE_SIZE);
    Save_ApplyLoaded();
    QuickSave_NoteLoaded();
}

// The same steps as after loading from the menu of the game
static void FinishLoading(void)
{
    if (!ScreenFx_IsFadeDone())
        return;
    s_IsLoading = false;
    Sound_StopEffects(g_Sound);
    MainMenu_ResetAndReleaseEquip();
    UseBuffer();
    Field_RequestArea(g_GameState.nextArea, g_GameState.entryPoint);
    GameState_SetLoadFlag();
}

static void UpdateAutosave(int area)
{
    if (s_WasLoaded) {
        s_WasLoaded = false;
        s_SavedArea = area;
    }
    if (area != s_NewArea) {
        s_NewArea = area;
        s_FreeSteps = 0;
    }
    if (area == s_SavedArea || ++s_FreeSteps < WAIT_FOR_AUTOSAVE)
        return;
    s_SavedArea = area;
    if (Settings_Get(SETTING_AUTOSAVES) && CanSaveHere())
        Prepare(SAVE_SLOT_AUTO);
}

void QuickSave_Update(int area, bool canOpenMenu)
{
    const bool wantsSave = Platform_TakeAction(INPUT_QUICK_SAVE) != 0;
    const bool wantsLoad = Platform_TakeAction(INPUT_QUICK_LOAD) != 0;
    if (s_IsLoading) {
        FinishLoading();
        return;
    }
    if (s_Pending) {
        if (!SmallPicture_IsWanted())
            Write();
        return;
    }
    if (canOpenMenu)
        UpdateAutosave(area);
    if (s_Pending)
        return;
    if (wantsLoad && canOpenMenu)
        StartLoading();
    else if (wantsSave && canOpenMenu && CanSaveHere())
        Prepare(SAVE_SLOT_QUICK);
    else if (wantsSave)
        Notice_Show(s_NotHere);
}

void QuickSave_NoteLoaded(void)
{
    s_WasLoaded = true;
}

bool QuickSave_SaveForRestart(void)
{
    if (!CanSaveHere())
        return false;
    TakeMoment();
    Turn_Save(s_Buffer);
    return SaveFile_Write(SAVE_GAME, SAVE_SLOT_LANGUAGE, &s_Info, s_Buffer, sizeof(s_Buffer), 0) != 0;
}

bool QuickSave_LoadAfterRestart(void)
{
    static bool isDone;
    if (isDone)
        return false;
    isDone = true;
    if (!SaveFile_Read(SAVE_GAME, SAVE_SLOT_LANGUAGE, s_Buffer, sizeof(s_Buffer)))
        return false;
    SaveFile_Remove(SAVE_GAME, SAVE_SLOT_LANGUAGE);
    UseBuffer();
    return true;
}
