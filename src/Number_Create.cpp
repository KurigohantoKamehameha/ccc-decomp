#include "game/funcs.h"

struct T {
    char b[0x1];
};
extern "C" struct T *g_Number;
extern "C" void Number_Ctor(struct T *);

extern "C" bool Number_Create(void)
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
