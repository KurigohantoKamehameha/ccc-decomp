#include "game/string_list_funcs.h"
#include "game/name_entry.h"
#include "game/name_entry_res_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/name_entry_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" char s_interface_nameentry_msg_bin[1];
extern "C" char s_interface_nameentry_kanji_bin[1];
extern "C" char s_interface_nameentry_ne_all_dat[1];
extern "C" char s_interface_nameentry_0000_mob[1];
extern "C" char s_interface_nameentry_0000_txb[1];

void NameEntry_LoadAssets(NameEntry *entry)
{
    NameEntryRes_Clear(&entry->files);
    entry->files = StringList_Load((char *)&s_interface_nameentry_msg_bin);
    if (FileRef_Load((int)&s_interface_nameentry_kanji_bin, (FileRef *)&entry->kanji, (int)&entry->kanji.size) &&
        LayoutRes_Load((const char *)&s_interface_nameentry_ne_all_dat, 0x401, (void *)1) &&
        ResTable_Add((const char *)&s_interface_nameentry_0000_mob, 0x401))
        TexBank_Load((char *)&s_interface_nameentry_0000_txb, 0x12D, 0);
}
