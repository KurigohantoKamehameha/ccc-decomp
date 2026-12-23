#include "game/types.h"
typedef struct LayoutSlot { int f0; void *mob; } LayoutSlot;
typedef struct Screen { char pad[0x48]; LayoutSlot *layout; char pad4C[0xB8 - 0x4C]; int row; int rows; } Screen;
extern char D_089BCD28[1], D_089BCD34[1], D_089BCD18[1];
int Mob_FindPart(void *, const char *);
void Mob_SetPartOffset(void *, int, Vec4 *);
void Choice_PositionCursor(Screen *screen)
{
    Vec4 position;
    int part = Mob_FindPart(screen->layout->mob, D_089BCD28);
    position.x = 0.0f;
    position.y = (float)screen->row * 21.0f - (float)(screen->rows * 21 / 2);
    position.z = 0.0f;
    if (part != -1)
        Mob_SetPartOffset(screen->layout->mob, part, &position);
    part = Mob_FindPart(screen->layout->mob, D_089BCD34);
    if (part != -1)
        Mob_SetPartOffset(screen->layout->mob, part, &position);
    part = Mob_FindPart(screen->layout->mob, D_089BCD18);
    if (part != -1)
        Mob_SetPartOffset(screen->layout->mob, part, &position);
}
