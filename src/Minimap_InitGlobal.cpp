#include "game/minimap_funcs.h"

extern "C" char g_EnemyFlags[];
extern "C" char D_08A2949C[];
extern "C" int MinimapFlags_Ctor(void *);
extern "C" int __record_needed_destruction(void *);

int Minimap_InitGlobal(void)
{
    MinimapFlags_Ctor((&g_EnemyFlags));
    int r1 = __record_needed_destruction((&D_08A2949C));
    return r1;
}
