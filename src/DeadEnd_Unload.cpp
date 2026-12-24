#include "game/funcs.h"
#include "game/dead_end.h"
extern "C" char DeadEnd_ReleasePack_method[];
extern "C" int DeadEnd_SetState(void *, void *, int);

extern "C" int DeadEnd_Unload(DeadEnd *end)
{
    TexBank_Free(0x193);
    int result = DeadEnd_SetState(((char *)&end->state), (&DeadEnd_ReleasePack_method), 0);
    return result;
}
