#include "game/game_over.h"
#include "game/game_over_menu_funcs.h"
#include "game/mob_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
typedef struct Entry {
    int f0;
    void *data;
} Entry;

void GameOverMenu_Update(GameOver *over)
{
    switch (over->state) {
    case 0:
        GameOverMenu_UpdateMain(over);
        break;
    case 1:
        GameOverMenu_UpdateLoad(over);
        break;
    case 2: {
        void *layout = ((char *)&over->dialog);
        PopupDialog_Update((SvtSelect *)layout);
        if (!PopupDialog_IsOpen((PopupDialog *)layout)) {
            if (!over->dialog.choice)
                over->step = 20;
            over->state = 0;
        }
        break;
    }
    }
    Mob_Update((Mob *)(*(Entry **)&over->mob));
    Mob_UpdateParts((MobLayout *)((*(Entry **)&over->mob)->data), 0, 0, 0);
    if (over->step == 10) {
        Mob_Update((Mob *)(*(Entry **)&over->loadMob));
        Mob_UpdateParts((MobLayout *)((*(Entry **)&over->loadMob)->data), 0, 0, 0);
    }
}
}
