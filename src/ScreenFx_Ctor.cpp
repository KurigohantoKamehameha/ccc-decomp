#include "game/screen_buffers.h"
#include "game/screen_fx_funcs.h"


ScreenBuffers *ScreenFx_Ctor(ScreenBuffers *screenBuffers)
{
    screenBuffers->work0 = (int)(0x88000);
    screenBuffers->work1 = (int)(0xAA000);
    screenBuffers->work2 = (int)(0xCD000);
    return screenBuffers;
}
