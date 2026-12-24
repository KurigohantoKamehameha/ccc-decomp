#include "game/game_over.h"

extern "C" {
typedef struct Entry
{
    int f0;
    void *data;
} Entry;

extern void GameOverMenu_UpdateMain(GameOver *), GameOverMenu_UpdateLoad(GameOver *), PopupDialog_Update(void *),
    Mob_Update(Entry *), Mob_UpdateParts(void *, void *, void *, void *);
extern int PopupDialog_IsOpen(void *);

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
        PopupDialog_Update(layout);
        if (!PopupDialog_IsOpen(layout)) {
            if (!over->dialog.choice)
                over->step = 20;
            over->state = 0;
        }
        break;
    }
    }
    Mob_Update((*(Entry **)&over->mob));
    Mob_UpdateParts((*(Entry **)&over->mob)->data, 0, 0, 0);
    if (over->step == 10) {
        Mob_Update((*(Entry **)&over->loadMob));
        Mob_UpdateParts((*(Entry **)&over->loadMob)->data, 0, 0, 0);
    }
}
}
