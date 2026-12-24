#include "game/choice_funcs.h"
#include "game/mem_funcs.h"
#include "game/choice_globals.h"

struct T;

void Choice_Open(void)
{
    if (!g_Choice) {
        T *r = 0;
        T *p = (T *)Mem_New(0x290);
        if (p) {
            Choice_Ctor((int)p);
            r = p;
        }
        g_Choice = (Choice *)r;
        Choice_LoadAssets((int)r);
    }
}
