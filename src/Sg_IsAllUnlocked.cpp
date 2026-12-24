#include "game/sg_funcs.h"

int Sg_IsAllUnlocked(Sg *sg)
{
    int result = Sg_CountUnlocked(sg);
    return ((unsigned int)(result ^ 9) < 1);
}
