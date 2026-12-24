#include "game/load_screen.h"
#include "game/load_screen_funcs.h"
#include "game/mob_funcs.h"

extern "C" {
typedef struct Entry
{
    int f0;
    void *ptr;
} Entry;

extern int Pak_PendingCount(void);

void LoadScreen_Update(LoadScreen *screen)
{
    if (!(screen->flags & 2)) {
        int ticks;
        if (!Pak_PendingCount())
            return;
        ticks = ++screen->ticks;
        screen->ticks = ticks <= 150 ? ticks : 150;
        if (!(screen->flags & 1) && screen->ticks < 150)
            return;
    }
    Mob_Update((Mob *)((Entry *)screen->mob));
    Mob_UpdateParts((MobLayout *)(((Entry *)screen->mob)->ptr), 0, 0, 0);
}
}
