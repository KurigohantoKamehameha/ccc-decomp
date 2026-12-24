#include "game/mem_funcs.h"
#include "game/number_funcs.h"
#include "game/number_globals.h"

struct T {
    char b[0x1];
};

bool Number_Create(void)
{
    if (!g_Number) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(1);
        if (p) {
            Number_Ctor(p);
            r = p;
        }
        g_Number = (Number *)r;
    }
    return g_Number != 0;
}
