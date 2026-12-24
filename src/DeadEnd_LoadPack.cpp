#include "game/dead_end.h"

extern "C" char DeadEnd_LoadAssets_method[];
extern "C" int DeadEnd_SetState(void *, void *, int);

extern "C" int DeadEnd_LoadPack(DeadEnd *end)
{
    int result = DeadEnd_SetState(((char *)&end->state), (&DeadEnd_LoadAssets_method), 0);
    return result;
}
