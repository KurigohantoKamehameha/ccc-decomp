#include "game/funcs.h"
#include "game/protos.h"
extern "C" int g_CurrentTextureId;
extern "C" void *g_CurrentTexture;
extern "C" void TexRef_BindImage(void *, int);

extern "C" void *Gfx_UseTexture(unsigned int id)
{
    void *p;
    if (id == g_CurrentTextureId)
        return g_CurrentTexture;
    p = TexBank_GetImage(id);
    if (!p)
        return 0;
    TexRef_BindImage(p, id);
    g_CurrentTexture = p;
    g_CurrentTextureId = id;
    return p;
}
