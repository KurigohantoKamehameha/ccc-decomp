#include "game/name_entry.h"
#include "game/name_entry_res_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/name_entry_funcs.h"
#include "game/res_table_funcs.h"
#include "game/string_list_funcs.h"
#include "game/tex_bank_funcs.h"

void NameEntry_Unload(NameEntry *entry)
{
    TexBank_Free(0x12D);
    ResTable_Remove(0x401);
    LayoutRes_Unload(0x401);
    FileRef_Free((FileRef *)((char *)entry + 76));
    StringList_Free(entry->files);
    NameEntryRes_Release(((char *)&entry->files));
}
