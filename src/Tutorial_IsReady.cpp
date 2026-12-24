#include "game/tutorial.h"

extern "C" int Tutorial_IsReady(Tutorial *tutorial)
{
    if (tutorial->state != 4) {
        return 0;
    }
    return 1;
}
