#include "game/tex_ref.h"

extern "C" TexRef *TexRef_Ctor(TexRef *q)
{
    q->texture = 0;
    return q;
}
