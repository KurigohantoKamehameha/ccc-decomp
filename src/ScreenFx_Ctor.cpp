#include "game/screen_buffers.h"

extern "C" char D_88000[]; extern "C" char D_AA000[]; extern "C" char D_CD000[];

extern "C" ScreenBuffers* ScreenFx_Ctor(ScreenBuffers* b){ b->f8 = (int)(D_88000); b->fC = (int)(D_AA000); b->f10 = (int)(D_CD000); return b; }
