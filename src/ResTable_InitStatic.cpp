#include "game/res_table_funcs.h"
#include "game/tex_bank_entry_funcs.h"

extern "C" char g_ResTable[];
extern "C" void __vec_new(void *, int, int, void (*)(void));

void ResTable_InitStatic(void)
{
    __vec_new(g_ResTable, 0x100, 0x10, (void (*)())TexBankEntry_Ctor);
}
