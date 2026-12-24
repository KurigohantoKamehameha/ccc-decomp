#include "game/select_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/select_globals.h"

extern "C" {
extern char D_089BCAA8[1];
extern char D_089BCAC4[1];
extern int StringList_Load(char *path);

void Select_LoadAssets(void)
{
    float position[4];
    position[0] = 240.0f;
    position[1] = 136.0f;
    position[2] = 0.0f;
    D_08A29520 = StringList_Load(D_089BCAA8);
    LayoutRes_Load(D_089BCAC4, 0x33, (void *)1);
    Mob_MoveRootParts((Script *)(void *)LayoutRes_Get(0x33, 1), (const Vec3A *)position);
    Mob_SetFrame((Script *)(void *)LayoutRes_Get(0x33, 1), 0x112);
    Mob_SetPriority((Script *)(void *)LayoutRes_Get(0x33, 1), 0);
    Mob_SetPartFlags((Script *)(void *)LayoutRes_Get(0x33, 1), 0x200);
}
}
