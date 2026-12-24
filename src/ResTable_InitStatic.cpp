extern "C" char g_ResTable[];
extern "C" void TexBankEntry_Ctor(void);
extern "C" void __vec_new(void *, int, int, void (*)(void));

extern "C" void ResTable_InitStatic(void)
{
    __vec_new(g_ResTable, 0x100, 0x10, TexBankEntry_Ctor);
}
