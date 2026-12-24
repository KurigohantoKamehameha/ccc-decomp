#include "game/res_table.h"
#include "game/mob_anim.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob_anim_funcs.h"
#include "game/pack_file_funcs.h"
#include "game/res_table_funcs.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct Sub8E5
{
    int keyCount;
    int keys;
} Sub8E5;

typedef struct Entry8E5
{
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
#ifdef __cplusplus
}
#endif
