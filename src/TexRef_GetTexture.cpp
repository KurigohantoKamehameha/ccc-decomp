#include "game/tex_ref.h"
#include "game/texture.h"

extern "C" Texture *TexRef_GetTexture(TexRef *s)
{
    return ((Texture *)s->texture);
}
