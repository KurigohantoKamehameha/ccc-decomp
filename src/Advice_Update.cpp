extern "C" {
#include "game/layout.h"
#include "game/advice.h"
}

struct C {
    unsigned char st;
};

extern "C" void Advice_CallState(Advice *, Advice *);
extern "C" int Advice_IsState(Advice *, const char *);
extern "C" char Advice_UpdateMotion_method[1];
extern "C" void Layout_Update(Layout *);
extern "C" void Advice_Close(void);

extern "C" void Advice_Update(Advice *advice)
{
    Advice *m = ((Advice *)&advice->state);
    Advice_CallState(m, advice);
    if (Advice_IsState(m, Advice_UpdateMotion_method) != 0) {
        Layout_Update(&advice->layout);
    }
    C *c = ((C *)&advice->params);
    if (c->st == 1)
        Advice_Close();
}
