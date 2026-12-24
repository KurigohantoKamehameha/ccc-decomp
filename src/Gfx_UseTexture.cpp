#include "game/gfx_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_ref_funcs.h"
#include "game/gfx_cmd_globals.h"

void *Gfx_UseTexture(unsigned int id)
{
    void *p;
    if (id == g_CurrentTextureId)
        return (void *)g_CurrentTexture;
    p = TexBank_GetImage(id);
    if (!p)
        return 0;
    TexRef_BindImage((TexRef *)p, id);
    g_CurrentTexture = (int)p;
    g_CurrentTextureId = id;
    return p;
}
