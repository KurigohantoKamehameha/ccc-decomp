#include "game/funcs.h"
#include "game/protos.h"
#include "game/select_funcs.h"

extern "C" {
extern char D_089BCAA8[1];
extern char D_089BCAC4[1];
extern int D_08A29520;
extern int StringList_Load(char *path);
extern void Mob_SetPartFlags(void *layout, int flags);
extern void Mob_SetPriority(void *layout, int id);
extern void Mob_MoveRootParts(void *layout, const float *position);

void Select_LoadAssets(void)
{
    float position[4];
    position[0] = 240.0f;
    position[1] = 136.0f;
    position[2] = 0.0f;
    D_08A29520 = StringList_Load(D_089BCAA8);
    LayoutRes_Load(D_089BCAC4, 0x33, (void *)1);
    Mob_MoveRootParts((void *)LayoutRes_Get(0x33, 1), position);
    Mob_SetFrame((void *)LayoutRes_Get(0x33, 1), 0x112);
    Mob_SetPriority((void *)LayoutRes_Get(0x33, 1), 0);
    Mob_SetPartFlags((void *)LayoutRes_Get(0x33, 1), 0x200);
}
}
