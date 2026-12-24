#include "game/funcs.h"
#include "game/protos.h"
#include "game/name_entry.h"
extern "C" int StringList_Free(int);
extern "C" int NameEntryRes_Release(void *);

extern "C" int NameEntry_Unload(NameEntry *entry)
{
    TexBank_Free(0x12D);
    ResTable_Remove(0x401);
    LayoutRes_Unload(0x401);
    FileRef_Free(((char *)entry + 76));
    StringList_Free(entry->files);
    int result = NameEntryRes_Release(((char *)&entry->files));
    return result;
}
