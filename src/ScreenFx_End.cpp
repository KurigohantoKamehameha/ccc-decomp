#include "game/screen_buffers.h"

extern "C" int g_GuPixelFormat;
extern "C" void sceGuDrawBufferList(int, void *, int);
extern "C" void sceGuSetAllStatus(void *);
extern "C" void sceGuColor(int);

extern "C" void ScreenFx_End(ScreenBuffers *screenBuffers)
{
    sceGuDrawBufferList(g_GuPixelFormat, screenBuffers->frame, 0x200);
    sceGuSetAllStatus(screenBuffers->allStatus);
    sceGuColor(0);
}
