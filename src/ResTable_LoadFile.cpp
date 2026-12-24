#include "game/res_table.h"
#include "game/mob_anim.h"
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

int File_Load(const char *, int, int, int, int, int);
int PackFile_GetCount(ResTableEntry *);
void *Mem_NewArray(int);
void *memset(void *, int, int);
int *PackFile_GetSizes(ResTableEntry *);
MobAnim *PackFile_GetData(ResTableEntry *, int);
Sub8E5 *MobAnim_GetTracks(MobAnim *);
int MobAnim_GetTrackKeys(MobAnim *, int);
const char *PackFile_GetName(ResTableEntry *, int);
int atoi(const char *);

int ResTable_LoadFile(const char *path, ResTableEntry *resTableEntry, int a2)
{
    int i;
    Entry8E5 *x;
    int *flags;
    resTableEntry->data = (void *)File_Load(path, 0, 0, -1, 0, 0);
    if (!resTableEntry->data)
        return 0;
    resTableEntry->count = PackFile_GetCount(resTableEntry);
    x = (Entry8E5 *)Mem_NewArray(resTableEntry->count * 8);
    memset(x, 0, resTableEntry->count * 8);
    flags = PackFile_GetSizes(resTableEntry);
    for (i = 0; i < resTableEntry->count; i++) {
        if (flags[i]) {
            int j, id;
            const char *s;
            x[i].item = PackFile_GetData(resTableEntry, i);
            x[i].item->tracks = (MobAnimTrack *)MobAnim_GetTracks(x[i].item);
            for (j = 0; j < x[i].item->trackCount; j++) {
                x[i].item->tracks[j].keys = (void *)MobAnim_GetTrackKeys(x[i].item, j);
            }
            id = i;
            s = PackFile_GetName(resTableEntry, i);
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
