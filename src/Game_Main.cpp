#include "game/time_icon_funcs.h"
#include "game/common_ui_funcs.h"
#include "game/font_funcs.h"
#include "game/file_task_funcs.h"
#include "game/game_funcs.h"
#include "game/dungeon_next_funcs.h"
#include "game/frame_funcs.h"
#include "game/event_ui_funcs.h"
#include "game/sound_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/play_time_funcs.h"
#include "game/skill_icon_funcs.h"
#include "game/game_globals.h"
#include "game/sound_globals.h"

extern "C" {
extern const char D_08A2117C[];
void func_08988230(void);
int Pak_Request(const char *, unsigned, int, void *(*)(int, int), void (*)(void *));
int Pak_PendingCount(void);
int sceKernelDelayThread(int);
int sceKernelCheckCallback(void);
void Game_LoadInitData(void);
void Game_Frame(void);
}

void Game_Main(void)
{
    func_08988230();
    Game_InitSystem();
    Pak_Request(D_08A2117C, 2, -1, 0, 0);
    while (Pak_PendingCount()) {
        FileTask_Update();
        sceKernelDelayThread(10000);
        sceKernelCheckCallback();
    }
    Font_Init();
    Game_LoadInitData();
    LoadScreen_LoadAssets();
    EventUI_Create();
    CommonUi_Load();
    TimeIcon_Create();
    DungeonNext_Create();
    SkillIcon_Create();
    while (true) {
        if (g_GameSuspended)
            Frame_Run();
        else
            Game_Frame();
        Sound_Update((Sound *)g_Sound);
        FileTask_Update();
        PlayTime_Tick();
        sceKernelCheckCallback();
    }
}
