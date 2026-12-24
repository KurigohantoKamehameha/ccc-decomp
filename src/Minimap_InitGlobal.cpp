#include "game/minimap_funcs.h"
#include "game/minimap_flags_funcs.h"
#include "game/minimap_globals.h"

extern "C" char D_08A2949C[];
extern "C" int __record_needed_destruction(void *);

void Minimap_InitGlobal(void)
{
    MinimapFlags_Ctor((&g_EnemyFlags));
    __record_needed_destruction((&D_08A2949C));
}
