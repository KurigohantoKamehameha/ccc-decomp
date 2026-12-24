#include "game/screen_buffers.h"

extern "C" {
struct Vtx {
    unsigned short x, y, z;
};

extern int g_FrameIndex;
extern int g_GuPixelFormat;
void *sceGuGetAllStatus(void);
void sceGuTexFilter(int, int);
void sceGuTexFunc(int, int);
void sceGuTexMode(int, int, int, int);
void sceGuTexWrap(int, int);
void sceGuDrawBufferList(int, void *, int);
void sceGuSetAllStatus(int);
void sceGuLogicalOp(int);
void *sceGuGetMemory(int);
void sceGuDrawArray(int, int, int, void *, void *);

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
    sceGuDrawBufferList(g_GuPixelFormat, (void *)screenBuffers->work2, 0x100);
    sceGuSetAllStatus(0x40000);
    sceGuLogicalOp(0);
    v = (struct Vtx *)sceGuGetMemory(sizeof(struct Vtx) * 2);
    v[0].x = 0;
    v[0].y = 0;
    v[0].z = 0;
    v[1].x = 0x100;
    v[1].y = 0x48;
    v[1].z = 0;
    sceGuDrawArray(6, 0x800100, 2, 0, v);
    sceGuSetAllStatus(0);
}
}
