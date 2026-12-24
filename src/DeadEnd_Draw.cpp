#include "game/dead_end.h"

extern "C" char DeadEnd_UpdateMain_method[];
extern "C" int DeadEnd_IsState(void *, void *);
extern "C" int Surface_Draw(void *);

extern "C" void DeadEnd_Draw(DeadEnd *end)
{
    int result = DeadEnd_IsState(((char *)&end->state), (&DeadEnd_UpdateMain_method));
    if (result == 0) {
        return;
    }
    Surface_Draw(((char *)&end->image));
}
