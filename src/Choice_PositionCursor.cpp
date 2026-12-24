#include "game/choice.h"
#include "game/types.h"
#include "game/choice_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"
#include "game/choice_globals.h"

extern "C" {
typedef struct LayoutSlot {
    int f0;
    void *mob;
} LayoutSlot;

extern char D_089BCD28[1], D_089BCD34[1];

void Choice_PositionCursor(Choice *screen)
{
    Vec4 position;
    int part = Mob_FindPart((Script *)(((LayoutSlot *)screen->mob)->mob), D_089BCD28);
    position.x = 0.0f;
    position.y = (float)screen->row * 21.0f - (float)(screen->rowCount * 21 / 2);
    position.z = 0.0f;
    if (part != -1)
        Mob_SetPartOffset((Script *)(((LayoutSlot *)screen->mob)->mob), part, &position);
    part = Mob_FindPart((Script *)(((LayoutSlot *)screen->mob)->mob), D_089BCD34);
    if (part != -1)
        Mob_SetPartOffset((Script *)(((LayoutSlot *)screen->mob)->mob), part, &position);
    part = Mob_FindPart((Script *)(((LayoutSlot *)screen->mob)->mob), D_089BCD18);
    if (part != -1)
        Mob_SetPartOffset((Script *)(((LayoutSlot *)screen->mob)->mob), part, &position);
}
}
