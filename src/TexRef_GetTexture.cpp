#include "game/tex_ref.h"
#include "game/texture.h"
#include "game/tex_ref_funcs.h"

Texture *TexRef_GetTexture(TexRef *texRef)
{
    return ((Texture *)texRef->texture);
}
