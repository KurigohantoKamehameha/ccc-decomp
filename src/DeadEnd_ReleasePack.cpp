#include "game/dead_end.h"

extern "C" char DeadEnd_Finish_method[];
extern "C" int DeadEnd_SetState(void *, void *, int);

extern "C" int DeadEnd_ReleasePack(DeadEnd *end)
{
    int result = DeadEnd_SetState(((char *)&end->state), (&DeadEnd_Finish_method), 0);
    return result;
}
