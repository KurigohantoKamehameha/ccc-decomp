#include "game/dead_end.h"
#include "game/dead_end_funcs.h"

extern "C" char DeadEnd_LoadAssets_method[];
extern "C" int DeadEnd_SetState(void *, void *, int);

int DeadEnd_LoadPack(DeadEnd *end)
{
    int result = DeadEnd_SetState(((char *)&end->state), (&DeadEnd_LoadAssets_method), 0);
    return result;
}
