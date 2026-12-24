#include "game/load_screen.h"

extern "C" {
typedef struct Entry
{
    int f0;
    void *ptr;
} Entry;

extern int Pak_PendingCount(void);
extern void Mob_Update(Entry *);
extern void Mob_UpdateParts(void *, void *, void *, void *);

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
    Mob_Update(((Entry *)screen->mob));
    Mob_UpdateParts(((Entry *)screen->mob)->ptr, 0, 0, 0);
}
}
