#include "quick_save.h"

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

static const char *const s_Autosaved[LANGUAGE_COUNT] = {"オートセーブ", "Autosaved"};
static const char *const s_Saved[LANGUAGE_COUNT] = {"クイックセーブしました", "Quick save done"};
static const char *const s_NotHere[LANGUAGE_COUNT] = {"ここではセーブできません", "Saving is not possible here"};
static const char *const s_Failed[LANGUAGE_COUNT] = {"セーブできませんでした", "Could not save"};
static const char *const s_NoSave[LANGUAGE_COUNT] = {"クイックセーブがありません", "There is no quick save"};

static unsigned long long s_Buffer[(HEAD_SIZE + SAVE_SIZE) / 8];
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

static bool Write(const char *slot)
{
    SaveInfo info;
    const int flags = g_Save.startFlags;
    const float x = g_ResumePosX, y = g_PartnerResumeY, z = g_ResumePosZ;
    const int hasResumePoint = g_HasResumePoint;
    memset(&info, 0, sizeof(info));
    Save_SetResumePoint(RESUME_AT_POSITION, NO_AREA, 0);
    sceVfpuMemcpy((unsigned int *)s_Buffer + HEAD_SIZE / 4, (const unsigned int *)&g_Save, SAVE_SIZE);
    // The game goes on, so it must not find a place to resume at.
    g_Save.startFlags = flags;
    g_ResumePosX = x;
    g_PartnerResumeY = y;
    g_ResumePosZ = z;
    g_HasResumePoint = hasResumePoint;
    SaveData_FormatTitle(0, info.title, (char *)s_Buffer + HEAD_SIZE);
    SaveData_FormatDetail(0, info.detail, (Save *)((char *)s_Buffer + HEAD_SIZE));
    Platform_GetLocalDate(&info.date);
    return SaveFile_Write(SAVE_GAME, slot, &info, s_Buffer, sizeof(s_Buffer)) != 0;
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

// The same steps as after loading from the menu of the game
static void FinishLoading(void)
{
    if (!ScreenFx_IsFadeDone())
        return;
    s_IsLoading = false;
    Sound_StopEffects(g_Sound);
    MainMenu_ResetAndReleaseEquip();
    // Not memcpy, because the type of g_Save only covers its known first part.
    sceVfpuMemcpy((unsigned int *)&g_Save, (const unsigned int *)s_Buffer + HEAD_SIZE / 4, SAVE_SIZE);
    Save_ApplyLoaded();
    QuickSave_NoteLoaded();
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
        Notice_Show(Write(SAVE_SLOT_AUTO) ? s_Autosaved : s_Failed);
}

void QuickSave_Update(int area, bool canOpenMenu)
{
    const bool wantsSave = Platform_TakeAction(INPUT_QUICK_SAVE) != 0;
    const bool wantsLoad = Platform_TakeAction(INPUT_QUICK_LOAD) != 0;
    if (s_IsLoading) {
        FinishLoading();
        return;
    }
    if (canOpenMenu)
        UpdateAutosave(area);
    if (wantsLoad && canOpenMenu)
        StartLoading();
    else if (wantsSave)
        Notice_Show(!canOpenMenu || !CanSaveHere() ? s_NotHere : Write(SAVE_SLOT_QUICK) ? s_Saved : s_Failed);
}

void QuickSave_NoteLoaded(void)
{
    s_WasLoaded = true;
}
