#include "game/dungeon_menu_funcs.h"
#include "game/game_state_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/task_funcs.h"

void DungeonMenu_Close(DungeonMenu *dungeonMenu)
{
    int p0 = (int)dungeonMenu;
    MenuIndicator_Release((Layout *)(p0 + 80));
    ScrollBar_Release((void *)(p0 + 256));
    Task_SetEnabled((Task *)p0, 0);
    GameState_Set(0);
}
