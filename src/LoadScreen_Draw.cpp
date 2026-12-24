#include "game/load_screen.h"

extern "C" {
struct H {
    int a;
    int mob;
};

int Pak_PendingCount(void);
void Mob_Draw(int, float, float, void *);

void LoadScreen_Draw(struct LoadScreen *screen)
{
    if (!(screen->flags & 2)) {
        if (!Pak_PendingCount())
            return;
        if (!(screen->flags & 1) && screen->ticks < 150)
            return;
    }
    Mob_Draw(((struct H *)screen->mob)->mob, 0.0f, 0.0f, 0);
}
}
