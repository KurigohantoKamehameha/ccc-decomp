#include "game/title_advice.h"

struct B {
    int x;
    void *p;
};

extern "C" void Mob_Draw(void *, float, float, int);

extern "C" void TitleAdvice_Draw(struct TitleAdvice *advice)
{
    if (advice->state == 10)
        Mob_Draw(((struct B *)advice->mob)->p, 0.0f, 0.0f, 0);
}
