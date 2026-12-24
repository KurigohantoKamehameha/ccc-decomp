#include "game/screen_state.h"
#include "game/progress.h"
#include "game/progress_funcs.h"

extern "C" const ScreenStateFunc Progress_Finish_method;

void Progress_ReleasePack(Progress *progress)
{
    Progress_SetState(&progress->state, Progress_Finish_method, 0);
}
