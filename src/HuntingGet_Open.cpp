#include "game/hunting_get_funcs.h"
#include "game/mem_funcs.h"

struct T;
extern "C" struct T *g_HuntingGet;

void HuntingGet_Open(int a)
{
    if (!g_HuntingGet) {
        struct T *p = (struct T *)Mem_New(0x5C);
        if (p) {
            HuntingGet_Ctor(p, a);
        }
    }
}
