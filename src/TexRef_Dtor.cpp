#include "game/mem_funcs.h"
#include "game/tex_ref_funcs.h"

void TexRef_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
