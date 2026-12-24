#include "game/screen_buffers.h"
#include "game/psp_funcs.h"
#include "game/screen_fx_funcs.h"
#include "game/frame_globals.h"
#include "game/screen_fx_globals.h"

extern "C" {
struct Vtx {
    unsigned short x, y, z;
};

void ScreenFx_Begin(ScreenBuffers *screenBuffers)
{
    int f = (g_FrameIndex & 1) ? 1 : 0;
    struct Vtx *v;
    screenBuffers->allStatus = sceGuGetAllStatus();
    screenBuffers->shownOffset = f ? 0 : 0x44000;
    screenBuffers->frame = (void *)(f ? 0x44000 : 0);
    sceGuTexFilter(1, 1);
    sceGuTexFunc(0, 0);
    sceGuTexMode(g_GuPixelFormat, 0, 0, 0);
    sceGuTexWrap(1, 1);
    sceGuDrawBufferList((void *)g_GuPixelFormat, (int *)screenBuffers->work2, 0x100);
    sceGuSetAllStatus((void *)0x40000);
    sceGuLogicalOp(0);
    v = (struct Vtx *)sceGuGetMemory(sizeof(struct Vtx) * 2);
    v[0].x = 0;
    v[0].y = 0;
    v[0].z = 0;
    v[1].x = 0x100;
    v[1].y = 0x48;
    v[1].z = 0;
    sceGuDrawArray(6, (void *)0x800100, 2, 0, v);
    sceGuSetAllStatus(0);
}
}
