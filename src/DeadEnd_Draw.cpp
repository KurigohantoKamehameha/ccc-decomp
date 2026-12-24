#include "game/dead_end.h"
#include "game/dead_end_funcs.h"
#include "game/surface_funcs.h"

extern "C" char DeadEnd_UpdateMain_method[];
extern "C" int DeadEnd_IsState(void *, void *);

void DeadEnd_Draw(DeadEnd *end)
{
    int result = DeadEnd_IsState(((char *)&end->state), (&DeadEnd_UpdateMain_method));
    if (result == 0) {
        return;
    }
    Surface_Draw(&end->image);
}
