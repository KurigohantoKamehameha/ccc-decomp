#include "game/progress.h"

extern "C" char Progress_LoadAssets_method[];
extern "C" int Progress_SetState(void *, void *, int);

extern "C" int Progress_LoadPack(Progress *progress)
{
    int result = Progress_SetState(((char *)&progress->state), (&Progress_LoadAssets_method), 0);
    return result;
}
