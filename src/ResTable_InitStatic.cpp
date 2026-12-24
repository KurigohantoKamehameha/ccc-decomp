#include "game/res_table_funcs.h"
#include "game/tex_bank_entry_funcs.h"
#include "game/res_table_globals.h"

extern "C" void __vec_new(void *, int, int, void (*)(void));

void ResTable_InitStatic(void)
{
    __vec_new(g_ResTable, 0x100, 0x10, (void (*)())TexBankEntry_Ctor);
}
