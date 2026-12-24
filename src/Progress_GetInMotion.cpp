#include "game/progress.h"

extern "C" {
int Progress_GetInMotion(struct Progress *progress)
{
    switch (progress->kind) {
    case 0:
        return 0;
    case 1:
        return 0;
    case 2:
        return 0;
    case 3:
        return 0;
    case 4:
        return 2;
    case 5:
        return 1;
    case 6:
        return 1;
    case 7:
        return 10;
    }
    return 0;
}
}
