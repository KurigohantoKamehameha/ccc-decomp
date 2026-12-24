#include "game/advice.h"
#include "game/advice_funcs.h"
#include "game/mem_funcs.h"

extern "C" struct Advice *g_Advice;
extern "C" void Advice_Ctor(struct Advice *);

bool Advice_Open(void)
{
    if (!g_Advice) {
        struct Advice *r = 0;
        struct Advice *p = (struct Advice *)Mem_New(0xD0);
        if (p) {
            Advice_Ctor(p);
            r = p;
        }
        g_Advice = r;
    }
    return g_Advice != 0;
}
