#include "game/tex_bank_funcs.h"

extern "C" unsigned char g_UseEdramTextures;

void TexBank_SetUseEdram(unsigned char v)
{
    g_UseEdramTextures = v;
}
