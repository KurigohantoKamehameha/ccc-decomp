#include "game/load_screen.h"

typedef struct { int f0; void *ptr; } Entry;

extern int Pak_PendingCount(void);
extern void Mob_Update(Entry *);
extern void Mob_UpdateParts(void *, void *, void *, void *);
void LoadScreen_Update(LoadScreen *screen)
{
    if (!(screen->f4C & 2)) {
        int ticks;
        if (!Pak_PendingCount())
            return;
        ticks = ++screen->f50;
        screen->f50 = ticks <= 150 ? ticks : 150;
        if (!(screen->f4C & 1) && screen->f50 < 150)
            return;
    }
    Mob_Update(((Entry *)screen->f48));
    Mob_UpdateParts(((Entry *)screen->f48)->ptr, 0, 0, 0);
}
