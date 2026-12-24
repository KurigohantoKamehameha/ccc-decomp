#include "game/load_screen.h"
#include "game/load_screen_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"
#include "game/pak_funcs.h"

extern "C" {
struct H {
    int a;
    int mob;
};

void LoadScreen_Draw(LoadScreen *screen)
{
    if (!(screen->flags & 2)) {
        if (!Pak_PendingCount())
            return;
        if (!(screen->flags & 1) && screen->ticks < 150)
            return;
    }
    Mob_Draw((Script *)(((struct H *)screen->mob)->mob), 0.0f, 0.0f, 0);
}
}
