#include "game/funcs.h"
struct T;
extern "C" T *g_Backlog;
extern "C" void Backlog_Ctor(T *);
extern "C" void Backlog_LoadMob(T *);

extern "C" bool Backlog_CreateInstance(int arg0, int arg1, int arg2, int arg3)
{
    if (!g_Backlog) {
        T *r = 0;
        T *p = (T *)Mem_New(0x100);
        if (p) {
            Backlog_Ctor(p);
            r = p;
        }
        g_Backlog = r;
        Backlog_LoadMob(r);
    }
    return g_Backlog != 0;
}
