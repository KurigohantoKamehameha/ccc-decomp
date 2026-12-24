#include "game/tutorial.h"
#include "game/tutorial_funcs.h"

int Tutorial_IsReady(Tutorial *tutorial)
{
    if (tutorial->state != 4) {
        return 0;
    }
    return 1;
}
