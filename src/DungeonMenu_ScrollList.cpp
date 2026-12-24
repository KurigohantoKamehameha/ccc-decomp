#include "game/dungeon_menu.h"
#include "game/types.h"

extern "C" {
typedef struct LayoutSlot {
    int f0;
    void *mob;
} LayoutSlot;

extern char D_089BBAC8[1];
int Mob_FindPart(void *, const char *);
void Mob_SetPartOffset(void *, int, Vec4 *);

void DungeonMenu_ScrollList(DungeonMenu *screen, int index)
{
    int part = Mob_FindPart(((LayoutSlot *)screen->mob)->mob, D_089BBAC8);
    if (part != -1) {
        Vec4 position;
        position.x = 0.0f;
        position.y = (float)(21 * index);
        position.z = 0.0f;
        Mob_SetPartOffset(((LayoutSlot *)screen->mob)->mob, part, &position);
    }
}
}
