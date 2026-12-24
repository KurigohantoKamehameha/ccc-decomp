#include "game/tex_ref.h"
#include "game/tex_ref_funcs.h"

TexRef *TexRef_Ctor(TexRef *texRef)
{
    texRef->texture = 0;
    return texRef;
}
