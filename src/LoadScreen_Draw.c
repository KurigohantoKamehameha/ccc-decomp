#include "game/load_screen.h"

struct H { int a; int f4; };

int Pak_PendingCount(void); void Mob_Draw(int, float, float, void *);
void LoadScreen_Draw(struct LoadScreen *screen)
{
    if (!(screen->flags & 2)) {
        if (!Pak_PendingCount()) return;
        if (!(screen->flags & 1) && screen->ticks < 150) return;
    }
    Mob_Draw(((struct H *)screen->mob)->f4, 0.0f, 0.0f, 0);
}
