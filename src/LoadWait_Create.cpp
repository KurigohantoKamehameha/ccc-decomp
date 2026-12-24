#include "game/funcs.h"
#include "game/scenes.h"
extern "C" struct LoadWait *g_LoadWait;
extern "C" void LoadWait_Ctor(struct LoadWait *);

extern "C" bool LoadWait_Create(int *arg0)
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
