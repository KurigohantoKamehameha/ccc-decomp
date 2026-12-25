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
    Entry8E5 *x;
    int *flags;
    resTableEntry->data = (void *)File_Load(path, 0, 0, -1, 0, 0);
    if (!resTableEntry->data)
        return 0;
    resTableEntry->count = PackFile_GetCount((ObjFilePack *)resTableEntry);
    x = (Entry8E5 *)Mem_NewArray(resTableEntry->count * 8);
    memset(x, 0, resTableEntry->count * 8);
    flags = (int *)PackFile_GetSizes(resTableEntry);
    for (i = 0; i < resTableEntry->count; i++) {
        if (flags[i]) {
            int j, id;
            const char *s;
            x[i].item = (MobAnim *)PackFile_GetData((ObjFilePack *)resTableEntry, i);
            x[i].item->tracks = (MobAnimTrack *)MobAnim_GetTracks(x[i].item);
            for (j = 0; j < x[i].item->trackCount; j++) {
                x[i].item->tracks[j].keys = (void *)MobAnim_GetTrackKeys(x[i].item, j);
            }
            id = i;
            s = PackFile_GetName((ObjFilePack *)resTableEntry, i);
            if (s)
                id = atoi(s);
            x[i].id = id;
        } else {
            x[i].item = 0;
        }
    }
    resTableEntry->id = a2;
    resTableEntry->resource = x;
    return 1;
}

void *ResTable_Add(const char *a, int id)
{
    int i;
    ResTableEntry *e;
    for (i = 0, e = g_ResTable; i < 256; i++, e++) {
        if (e->resource == 0)
            break;
        if (e->id == id)
            return 0;
    }
    if (i == 256)
        return 0;
    return (void *)ResTable_LoadFile(a, e, id);
}

void ResTable_FreeSlot(int i)
{
    ResTableEntry *e = &g_ResTable[i];
    if (e->resource) {
        Mem_FreeHeap3(e->resource);
        if (e->data) {
            ResTableEntry *f = e;
            File_Free(f->data);
        }
        e->resource = 0;
        e->id = -1;
        e->count = 0;
    }
}

void ResTable_Remove(int id)
{
    int i;
    ResTableEntry *e;
    for (i = 0, e = g_ResTable; i < 256; i++, e++) {
        if (e->id == id && e->resource != 0)
            break;
    }
    if (i != 256)
        ResTable_FreeSlot(i);
}

ResTableEntry *ResTable_Get(int id)
{
    ResTableEntry *e = g_ResTable;
    int i;
    for (i = 0; i < 256; i++, e++) {
        if (e->id == id && e->resource != 0)
            break;
    }
    if (i == 256)
        return 0;
    return e;
}

double *ResTable_GetItem(int id, int k)
{
    int i;
    ResTableEntry *e;
    for (i = 0, e = g_ResTable; i < 256; i++, e++) {
        if (e->id == id && e->resource != 0)
            break;
    }
    if (i == 256)
        return 0;
    return (double *)e->resource + k;
}

void ResTable_InitStatic(void)
{
    __vec_new(g_ResTable, 0x100, 0x10, (void (*)())TexBankEntry_Ctor);
}
