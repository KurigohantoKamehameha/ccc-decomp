#include "game/mem_funcs.h"
#include "game/number_funcs.h"

struct T {
    char b[0x1];
};
extern "C" struct T *g_Number;

bool Number_Create(void)
{
    if (!g_Number) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(1);
        if (p) {
            Number_Ctor(p);
            r = p;
        }
        g_Number = r;
    }
    return g_Number != 0;
}
