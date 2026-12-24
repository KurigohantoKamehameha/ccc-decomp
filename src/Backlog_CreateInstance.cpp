#include "game/backlog_funcs.h"
#include "game/mem_funcs.h"

struct T;
extern "C" T *g_Backlog;

bool Backlog_CreateInstance(void)
{
    if (!g_Backlog) {
        T *r = 0;
        T *p = (T *)Mem_New(0x100);
        if (p) {
            Backlog_Ctor((Backlog *)p);
            r = p;
        }
        g_Backlog = r;
        Backlog_LoadMob((Backlog *)r);
    }
    return g_Backlog != 0;
}
