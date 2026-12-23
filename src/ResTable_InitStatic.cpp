extern "C" char D_08B68AD8[];
extern "C" void TexBankEntry_Ctor(void);
extern "C" void __vec_new(void*, int, int, void (*)(void));
extern "C" void ResTable_InitStatic(void){ __vec_new(D_08B68AD8, 0x100, 0x10, TexBankEntry_Ctor); }
