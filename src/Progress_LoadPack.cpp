#include "game/screen_state.h"
#include "game/progress.h"
#include "game/progress_funcs.h"

extern "C" const ScreenStateFunc Progress_LoadAssets_method;

void Progress_LoadPack(Progress *progress)
{
    Progress_SetState(&progress->state, Progress_LoadAssets_method, 0);
}
