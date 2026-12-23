#include "game/types.h"
typedef struct LayoutSlot { int f0; void *mob; } LayoutSlot;
typedef struct Screen { char pad[0x4C]; LayoutSlot *layout; char pad50[0xB4 - 0x50]; int row; } Screen;
extern char D_089BCB58[1], D_089BCB64[1];
int Mob_FindPart(void *, const char *);
int Mob_Play(LayoutSlot *slot, int a, int b, int c);
void Mob_SetPartOffset(void *, int, Vec4 *);
void Select_PositionCursor(Screen *screen, int play)
{
    Vec4 position;
    int part;
    if (play)
        Mob_Play(screen->layout, -1, 0, 0);
    part = Mob_FindPart(screen->layout->mob, D_089BCB58);
    position.x = 0.0f;
    position.y = (float)screen->row * 21.0f;
    position.z = 0.0f;
    if (part != -1)
        Mob_SetPartOffset(screen->layout->mob, part, &position);
    part = Mob_FindPart(screen->layout->mob, D_089BCB64);
    if (part != -1)
        Mob_SetPartOffset(screen->layout->mob, part, &position);
}
