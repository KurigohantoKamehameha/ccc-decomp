#include "game/screen_state.h"
extern "C" {
#include "game/layout.h"
#include "game/advice.h"
#include "game/advice_funcs.h"
#include "game/layout_funcs.h"
}

struct C {
    unsigned char st;
};

extern "C" const ScreenStateFunc Advice_UpdateMotion_method;

void Advice_Update(Advice *advice)
{
    Advice *m = ((Advice *)&advice->state);
    Advice_CallState(m, advice);
    if (Advice_IsState((ScreenState *)m, Advice_UpdateMotion_method) != 0) {
        Layout_Update(&advice->layout);
    }
    C *c = ((C *)&advice->params);
    if (c->st == 1)
        Advice_Close();
}
