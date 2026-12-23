#include "game/types.h"

typedef struct LayoutSlot { int f0; void *mob; } LayoutSlot;
typedef struct Screen { char pad[0x48]; LayoutSlot *layout; } Screen;
extern char D_089BBAC8[1];
int Mob_FindPart(void *, const char *);
void Mob_SetPartOffset(void *, int, Vec4 *);
void DungeonMenu_ScrollList(Screen *screen, int index)
{
    int part = Mob_FindPart(screen->layout->mob, D_089BBAC8);
    if (part != -1) {
        Vec4 position;
        position.x = 0.0f; position.y = (float)(21 * index); position.z = 0.0f;
        Mob_SetPartOffset(screen->layout->mob, part, &position);
    }
}
