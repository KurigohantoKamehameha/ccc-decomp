#include "game/layout.h"
#include "game/progress.h"

extern "C" char Progress_UpdateMain_method[];
extern "C" int Progress_IsState(void *, void *);
extern "C" int Layout_Draw(Layout *);

extern "C" void Progress_Draw(Progress *progress)
{
    int result = Progress_IsState(((char *)&progress->state), (&Progress_UpdateMain_method));
    if (result == 0) {
        return;
    }
    Layout_Draw((Layout *)((char *)&progress->layout));
}
