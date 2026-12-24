extern "C" {
#include "game/pad.h"
#include "game/mob.h"
#include "game/dungeon_menu.h"
#include "game/dungeon_menu_funcs.h"
#include "game/item_funcs.h"
#include "game/mob_funcs.h"
#include "game/player_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/shop_funcs.h"
#include "game/sound_funcs.h"
#include "game/layout_funcs.h"
#include "game/dungeon_menu_globals.h"
#include "game/sound_globals.h"

inline bool Hit(int i)
{
    return g_Pad.btn[i].pressed == 0;
}

inline void Play_(int id, bool c)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, c, 0, 0x7F, 0x40);
}

inline void Play(int id)
{
    Play_(id, false);
}

inline int Min(int a, int b)
{
    if (a < b)
        return a;
    return b;
}

void DungeonMenu_UpdateOpen(DungeonMenu *dungeonMenu)
{
    int n;
    switch (dungeonMenu->step) {
    case 0:
        Play(0x21);
        Mob_Play(((Mob *)g_DungeonMenu->mob), -1, 7, 0);
        dungeonMenu->step = 1;
        dungeonMenu->skillRow = dungeonMenu->tabCursor = 0;
        dungeonMenu->skillCursor = 0;
        dungeonMenu->skillCount = Player_GetSkillCount();
        dungeonMenu->visibleSkills = 6;
        dungeonMenu->visibleSkills = Min(dungeonMenu->skillCount, 6);
        dungeonMenu->itemCursor = dungeonMenu->itemRow = 0;
        dungeonMenu->itemCount = Item_CountOwnedInCategory(1);
        dungeonMenu->visibleItems = 6;
        n = dungeonMenu->itemCount;
        dungeonMenu->visibleItems = Min(n, 6);
        float w = 126.0f, h = n * 21;
        ScrollBar_Setup(dungeonMenu->scrollBar, 0xFF92C928, 0xFF293E00, w, h, n);
        ScrollBar_SetLayer((ScrollBar *)dungeonMenu->scrollBar, 1);
        ScrollBar_SetPriority((ScrollBar *)dungeonMenu->scrollBar, 5);
        ScrollBar_SetAdditive((ScrollBar *)dungeonMenu->scrollBar);
        Shop_UpdateTabAndHelpIcons((Shop *)dungeonMenu);
        DungeonMenu_ScrollList(dungeonMenu, 0);
        dungeonMenu->listStep = 10;
        break;
    case 1:
        if (((Mob *)dungeonMenu->mob)->flags & 2)
            dungeonMenu->step = 10;
        break;
    case 10:
        n = 0;
        if (dungeonMenu->listStep == 10) {
            if (Hit(10)) {
                Play(5);
                Mob_Play(((Mob *)dungeonMenu->mob), -1, 8, 0);
                dungeonMenu->step = 20;
            } else if (Hit(5) || Hit(6)) {
                if (--dungeonMenu->tabCursor <= -1)
                    dungeonMenu->tabCursor = 1;
                n = 1;
            } else if (Hit(3) || Hit(7)) {
                if (++dungeonMenu->tabCursor > 1) {
                    dungeonMenu->tabCursor = 0;
                }
                n = 1;
            }
            if (n) {
                switch (dungeonMenu->tabCursor) {
                case 0:
                    dungeonMenu->helpMode = dungeonMenu->tab = 1;
                    DungeonMenu_ScrollList(dungeonMenu, dungeonMenu->itemCursor);
                    break;
                case 1:
                    dungeonMenu->tab = 2;
                    dungeonMenu->helpMode = 2;
                    DungeonMenu_ScrollList(dungeonMenu, dungeonMenu->skillCursor);
                    break;
                }
                Shop_UpdateTabAndHelpIcons((Shop *)dungeonMenu);
                Play(15);
            }
        }
        switch (dungeonMenu->tab) {
        case 1:
            DungeonMenu_UpdateItemList(dungeonMenu);
            break;
        case 2:
            DungeonMenu_UpdateSkillList(dungeonMenu);
            break;
        }
        break;
    case 20:
        if (((Mob *)dungeonMenu->mob)->flags & 2)
            DungeonMenu_Close(dungeonMenu);
        break;
    }
}
}
