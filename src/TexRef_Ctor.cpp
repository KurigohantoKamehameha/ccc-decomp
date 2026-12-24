#include "game/tex_ref.h"

extern "C" TexRef *TexRef_Ctor(TexRef *texRef)
{
    texRef->texture = 0;
    return texRef;
}
