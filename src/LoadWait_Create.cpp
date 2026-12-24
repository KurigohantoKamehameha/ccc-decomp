#include "game/scenes.h"
#include "game/load_wait_funcs.h"
#include "game/mem_funcs.h"
extern "C" struct LoadWait *g_LoadWait;

bool LoadWait_Create(int *arg0)
{
    if (!g_LoadWait) {
        struct LoadWait *r = 0;
        struct LoadWait *p = (struct LoadWait *)Mem_New(0x48);
        if (p) {
            LoadWait_Ctor(p);
            r = p;
        }
        g_LoadWait = r;
    }
    return g_LoadWait != 0;
}
