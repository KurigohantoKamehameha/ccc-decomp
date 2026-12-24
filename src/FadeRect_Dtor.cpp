#include "game/fade_rect_funcs.h"
#include "game/mem_funcs.h"

void FadeRect_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
