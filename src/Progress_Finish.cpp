#include "game/progress.h"

extern "C" int Progress_SetParam(void *, void *);

extern "C" int Progress_Finish(Progress *progress)
{
    unsigned char l0;
    l0 = 1;
    int result = Progress_SetParam(((char *)&progress->state), (&l0));
    return result;
}
