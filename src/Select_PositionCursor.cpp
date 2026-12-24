#include "game/select.h"
#include "game/types.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/select_funcs.h"
#include "game/layout_funcs.h"
#include "game/select_globals.h"

extern "C" {
extern char D_089BCB58[1];

void Select_PositionCursor(Select *screen, int play)
{
    Vec4 position;
    int part;
    if (play)
        Mob_Play(((Mob *)screen->mob), -1, 0, 0);
    part = Mob_FindPart(((Mob *)screen->mob)->layout, D_089BCB58);
    position.x = 0.0f;
    position.y = (float)screen->row * 21.0f;
    position.z = 0.0f;
    if (part != -1)
        Mob_SetPartOffset(((Mob *)screen->mob)->layout, part, &position);
    part = Mob_FindPart(((Mob *)screen->mob)->layout, D_089BCB64);
    if (part != -1)
        Mob_SetPartOffset(((Mob *)screen->mob)->layout, part, &position);
}
}
