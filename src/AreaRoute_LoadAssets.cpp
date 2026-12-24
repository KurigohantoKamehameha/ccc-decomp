#include "game/funcs.h"
#include "game/protos.h"
#include "game/area_route.h"

extern "C" {
typedef struct Task
{
    char pad[0x1C];
    int *mode;
} Task;

extern char D_089BB9E8[1], D_089BBA0C[1], D_089BBA34[1];
extern void Mob_MoveRootParts(void *, float *), Mob_SetFrame(void *, int), Mob_SetPriority(void *, int);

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
    Mob_MoveRootParts((void *)LayoutRes_Get(0x4D, 1), pos);
    Mob_SetFrame((void *)LayoutRes_Get(0x4D, 1), 0xFF);
    Mob_SetPriority((void *)LayoutRes_Get(0x4D, 1), 1);
    Task *task = (Task *)Mob_CreateOrFail(1, (void *)LayoutRes_Get(0x4D, 1), -1, 0, 0);
    areaRoute->mob = task;
    *task->mode = mode;
}
}
