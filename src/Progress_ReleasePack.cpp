#include "game/progress.h"

extern "C" char Progress_Finish_method[];
extern "C" int Progress_SetState(void *, void *, int);

extern "C" int Progress_ReleasePack(Progress *progress)
{
    int result = Progress_SetState(((char *)&progress->state), (&Progress_Finish_method), 0);
    return result;
}
