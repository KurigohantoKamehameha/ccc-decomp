#include "game/screen_state.h"
extern "C" {
#include "game/layout.h"
#include "game/progress.h"
#include "game/layout_funcs.h"
#include "game/progress_funcs.h"
}

struct C {
    unsigned char st;
};

extern "C" const ScreenStateFunc Progress_UpdateMain_method;

void Progress_Update(Progress *progress)
{
    Progress *m = ((Progress *)&progress->state);
    Progress_CallState(m, progress);
    if (Progress_IsState((ScreenState *)m, Progress_UpdateMain_method) != 0) {
        Layout_Update(&progress->layout);
    }
    C *c = ((C *)&progress->params);
    if (c->st == 1)
        Progress_Close();
}
