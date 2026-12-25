#include "game/res_table.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob_anim.h"
#include "game/mob_anim_funcs.h"
#include "game/pack_file_funcs.h"
#include "game/res_table_funcs.h"
#include "game/res_table_globals.h"
#include "game/tex_bank_entry_funcs.h"

extern "C" {
extern void __vec_new(void *, int, int, void (*)(void));
}

typedef struct Entry8E5 {
    int id;
    MobAnim *item;
} Entry8E5;

int ResTable_LoadFile(const char *path, ResTableEntry *resTableEntry, int a2)
{
    int i;
    Entry8E5 *items;
    int *flags;
    resTableEntry->data = (void *)File_Load(path, 0, 0, -1, 0, 0);
    if (!resTableEntry->data)
        return 0;
    resTableEntry->count = PackFile_GetCount((ObjFilePack *)resTableEntry);
    items = (Entry8E5 *)Mem_NewArray(resTableEntry->count * 8);
    memset(items, 0, resTableEntry->count * 8);
    flags = (int *)PackFile_GetSizes(resTableEntry);
    for (i = 0; i < resTableEntry->count; i++) {
        if (flags[i]) {
            int j, id;
            const char *name;
            items[i].item = (MobAnim *)PackFile_GetData((ObjFilePack *)resTableEntry, i);
            items[i].item->tracks = (MobAnimTrack *)MobAnim_GetTracks(items[i].item);
            for (j = 0; j < items[i].item->trackCount; j++) {
                items[i].item->tracks[j].keys = (void *)MobAnim_GetTrackKeys(items[i].item, j);
            }
            id = i;
            name = PackFile_GetName((ObjFilePack *)resTableEntry, i);
            if (name)
                id = atoi(name);
            items[i].id = id;
        } else {
            items[i].item = 0;
        }
    }
    resTableEntry->id = a2;
    resTableEntry->resource = items;
    return 1;
}

void *ResTable_Add(const char *path, int id)
{
    int i;
    ResTableEntry *entry;
    for (i = 0, entry = g_ResTable; i < 256; i++, entry++) {
        if (entry->resource == 0)
            break;
        if (entry->id == id)
            return 0;
    }
    if (i == 256)
        return 0;
    return (void *)ResTable_LoadFile(path, entry, id);
}

void ResTable_FreeSlot(int slotIndex)
{
    ResTableEntry *entry = &g_ResTable[slotIndex];
    if (entry->resource) {
        Mem_FreeHeap3(entry->resource);
        if (entry->data) {
            ResTableEntry *f = entry;
            File_Free(f->data);
        }
        entry->resource = 0;
        entry->id = -1;
        entry->count = 0;
    }
}

void ResTable_Remove(int id)
{
    int i;
    ResTableEntry *entry;
    for (i = 0, entry = g_ResTable; i < 256; i++, entry++) {
        if (entry->id == id && entry->resource != 0)
            break;
    }
    if (i != 256)
        ResTable_FreeSlot(i);
}

ResTableEntry *ResTable_Get(int id)
{
    ResTableEntry *entry = g_ResTable;
    int i;
    for (i = 0; i < 256; i++, entry++) {
        if (entry->id == id && entry->resource != 0)
            break;
    }
    if (i == 256)
        return 0;
    return entry;
}

double *ResTable_GetItem(int id, int index)
{
    int i;
    ResTableEntry *entry;
    for (i = 0, entry = g_ResTable; i < 256; i++, entry++) {
        if (entry->id == id && entry->resource != 0)
            break;
    }
    if (i == 256)
        return 0;
    return (double *)entry->resource + index;
}

void ResTable_InitStatic(void)
{
    __vec_new(g_ResTable, 0x100, 0x10, (void (*)())TexBankEntry_Ctor);
}
