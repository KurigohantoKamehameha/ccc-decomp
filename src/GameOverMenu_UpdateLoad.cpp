#include "game/game_over.h"
#include "game/game_over_menu_funcs.h"
#include "game/mob_funcs.h"
#include "game/save_dialog_funcs.h"
#include "game/save_dialog_task_funcs.h"
#include "game/save_funcs.h"
#include "game/system_dialog_funcs.h"
#include "game/layout_funcs.h"
#include "game/system_dialog_globals.h"

struct MobView {
    unsigned int flags;
};

struct SaveSlot {
    char pad0[0x48];
    char data[1];
};

struct SaveMenu {
    char pad0[0x48];
    SaveSlot *slot;
};

void GameOverMenu_UpdateLoad(GameOver *screen)
{
    switch (screen->loadStep) {
    case 0:
        ((MobView *)screen->mob)->flags &= ~1u;
        ((MobView *)screen->loadMob)->flags &= ~1u;
        Mob_Play((Mob *)(int)(((MobView *)screen->mob)), -1, 4, 0);
        Mob_Play((Mob *)(int)(((MobView *)screen->loadMob)), -1, 5, 0);
        screen->loadStep = 1;
        break;
    case 1:
        if (((MobView *)screen->mob)->flags & 2) {
            SaveDialogTask_Request((SaveDialogTask *)((SaveMenu *)g_SystemDialog)->slot, 1);
            screen->loadStep = 10;
        }
        break;
    case 10:
        if (SystemDialog_IsBusy((SystemDialog *)((SaveMenu *)g_SystemDialog)))
            break;
        ((MobView *)screen->mob)->flags &= ~1u;
        ((MobView *)screen->loadMob)->flags &= ~1u;
        Mob_Play((Mob *)(int)(((MobView *)screen->mob)), -1, 4, 1);
        Mob_Play((Mob *)(int)(((MobView *)screen->loadMob)), -1, 5, 1);
        screen->loadStep = 11;
        break;
    case 11:
        if (!(((MobView *)screen->mob)->flags & 2))
            break;
        ((MobView *)screen->loadMob)->flags |= 1;
        Mob_Play((Mob *)(int)(((MobView *)screen->loadMob)), -1, 3, 0);
        if (!SaveDialog_GetResult((SaveDialog *)((SaveMenu *)g_SystemDialog)->slot->data, 0)) {
            Save_LoadFromDialog();
            screen->step = 20;
        }
        screen->state = 0;
        break;
    }
}
