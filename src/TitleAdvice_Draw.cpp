#include "game/title_advice.h"
#include "game/mob_funcs.h"
#include "game/title_advice_funcs.h"
#include "game/layout_funcs.h"

struct B {
    int x;
    void *p;
};

void TitleAdvice_Draw(TitleAdvice *advice)
{
    if (advice->state == 10)
        Mob_Draw((Script *)(((struct B *)advice->mob)->p), 0.0f, 0.0f, 0);
}
