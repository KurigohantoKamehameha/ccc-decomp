#include "game/minimap_flags_funcs.h"

void *MinimapFlags_Ctor(void *p, int b, int c, int d)
{
    MinimapFlags_Clear((EnemyFlag *)p);
    return p;
}
