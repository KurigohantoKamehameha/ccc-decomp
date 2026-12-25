#include "game/gfx_cmd_funcs.h"
#include "game/gfx_cmd_globals.h"

extern "C" {
struct E {
    int a;
    int next;
};

struct P {
    struct E *e;
    struct E **p;
};

extern int g_GfxLayerCount, g_GfxPriorityCount;
extern struct P *g_GfxBackLists, *g_GfxLists;

void GfxCmd_ResetLists(void)
{
    int i, j;
    for (i = 0; i < g_GfxLayerCount; i++) {
        for (j = 0; j < g_GfxPriorityCount; j++) {
            g_GfxBackLists[i].e[j].next = 0;
            g_GfxBackLists[i].p[j] = &g_GfxBackLists[i].e[j];
            g_GfxLists[i].e[j].next = 0;
            g_GfxLists[i].p[j] = &g_GfxLists[i].e[j];
        }
    }
    g_GfxCmdBufferUsed = 0;
}
}
