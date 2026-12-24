#include "game/gfx_funcs.h"

void Gfx_PushScreenScissor(void *a, void *b)
{
    Gfx_PushScissorRect((int)a, (int)b, 0.0f, 0.0f, 480.0f, 272.0f);
}
