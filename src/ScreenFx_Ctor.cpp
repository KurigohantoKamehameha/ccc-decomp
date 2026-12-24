#include "game/screen_buffers.h"

extern "C" char D_88000[];
extern "C" char D_AA000[];
extern "C" char D_CD000[];

extern "C" ScreenBuffers *ScreenFx_Ctor(ScreenBuffers *b)
{
    b->work0 = (int)(D_88000);
    b->work1 = (int)(D_AA000);
    b->work2 = (int)(D_CD000);
    return b;
}
