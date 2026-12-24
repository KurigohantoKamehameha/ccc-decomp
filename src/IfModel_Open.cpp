#include "game/funcs.h"
struct T;
extern "C" struct T *g_IfModel;
extern "C" void IfModel_Ctor(struct T *, int, int, int);

extern "C" void IfModel_Open(int a, int b, int c)
{
    if (!g_IfModel) {
        struct T *p = (struct T *)Mem_New(0x5C);
        if (p) {
            IfModel_Ctor(p, a, b, c);
        }
    }
}
