#include "game/area_route.h"
#include "game/area_route_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
typedef struct Task {
    char pad[0x1C];
    int *mode;
} Task;

extern char D_089BB9E8[1], D_089BBA0C[1], D_089BBA34[1];

void AreaRoute_LoadAssets(AreaRoute *areaRoute)
{
    float pos[4];
    int mode;
    pos[0] = 240.0f;
    pos[1] = 136.0f;
    pos[2] = 0.0f;
    TexBank_Load(D_089BB9E8, 0xFF, 0);
    LayoutRes_Load(D_089BBA0C, 0x4D, (void *)1);
    mode = 0x24;
    ResTable_Add(D_089BBA34, 0x24);
    Mob_MoveRootParts((Script *)(void *)LayoutRes_Get(0x4D, 1), (const Vec3A *)pos);
    Mob_SetFrame((Script *)(void *)LayoutRes_Get(0x4D, 1), 0xFF);
    Mob_SetPriority((Script *)(void *)LayoutRes_Get(0x4D, 1), 1);
    Task *task = (Task *)Mob_CreateOrFail(1, (Script *)(void *)LayoutRes_Get(0x4D, 1), -1, 0, 0);
    areaRoute->mob = task;
    *task->mode = mode;
}
}
