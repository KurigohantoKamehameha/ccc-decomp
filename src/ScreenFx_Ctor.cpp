#include "game/screen_buffers.h"
#include "game/screen_fx_funcs.h"

extern "C" char D_88000[];
extern "C" char D_AA000[];
extern "C" char D_CD000[];

ScreenBuffers *ScreenFx_Ctor(ScreenBuffers *screenBuffers)
{
    screenBuffers->work0 = (int)(D_88000);
    screenBuffers->work1 = (int)(D_AA000);
    screenBuffers->work2 = (int)(D_CD000);
    return screenBuffers;
}
