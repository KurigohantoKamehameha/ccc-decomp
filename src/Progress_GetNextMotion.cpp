#include "game/progress.h"
#include "game/progress_funcs.h"

extern "C" {
unsigned int Progress_GetNextMotion(Progress *progress)
{
    switch (progress->kind) {
    case 0:
        return 9;
    case 1:
        return 3;
    case 2:
        return 4;
    case 3:
        return 5;
    case 4:
        return 6;
    case 5:
        return 7;
    case 6:
        return 8;
    case 7:
        return 0xffffffff;
    default:
        return 9;
    }
}
}
