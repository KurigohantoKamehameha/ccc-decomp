#include "game/progress.h"

extern "C" int Progress_SetParam(void *, void *);

extern "C" void Progress_Finish(Progress *progress)
{
    unsigned char l0;
    l0 = 1;
    Progress_SetParam(((char *)&progress->state), (&l0));
}
