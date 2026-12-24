#include "game/minimap_flags_funcs.h"

void *MinimapFlags_Ctor(void *p)
{
    MinimapFlags_Clear((EnemyFlag *)p);
    return p;
}
