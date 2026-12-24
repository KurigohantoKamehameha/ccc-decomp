#include "game/screen_state.h"
#include "game/layout.h"
#include "game/progress.h"
#include "game/layout_funcs.h"
#include "game/progress_funcs.h"

extern "C" const ScreenStateFunc Progress_UpdateMain_method;

void Progress_Draw(Progress *progress)
{
    int result = Progress_IsState(&progress->state, Progress_UpdateMain_method);
    if (result == 0) {
        return;
    }
    Layout_Draw((Layout *)((char *)&progress->layout));
}
