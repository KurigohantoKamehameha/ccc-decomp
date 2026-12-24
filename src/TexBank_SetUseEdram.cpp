extern "C" unsigned char g_UseEdramTextures;

extern "C" void TexBank_SetUseEdram(unsigned char v)
{
    g_UseEdramTextures = v;
}
