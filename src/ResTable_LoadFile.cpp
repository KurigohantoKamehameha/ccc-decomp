#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    int keyCount;
    int keys;
} Sub8E5;
typedef struct {
    int flags;
    int trackCount;
    int length;
    Sub8E5 *tracks;
} Item8E5;
typedef struct {
    int id;
    Item8E5 *item;
} Entry8E5;
typedef struct {
    int data;
    int id;
    int count;
    Entry8E5 *entries;
} Obj8E5;
int File_Load(const char *, int, int, int, int, int);
int PackFile_GetCount(Obj8E5 *);
void *Mem_NewArray(int);
void *memset(void *, int, int);
int *PackFile_GetSizes(Obj8E5 *);
Item8E5 *PackFile_GetData(Obj8E5 *, int);
Sub8E5 *MobAnim_GetTracks(Item8E5 *);
int MobAnim_GetTrackKeys(Item8E5 *, int);
const char *PackFile_GetName(Obj8E5 *, int);
int atoi(const char *);
int ResTable_LoadFile(const char *path, Obj8E5 *o, int a2) {
    int i;
    Entry8E5 *x;
    int *flags;
    o->data = File_Load(path, 0, 0, -1, 0, 0);
    if (!o->data) return 0;
    o->count = PackFile_GetCount(o);
    x = (Entry8E5 *)Mem_NewArray(o->count * 8);
    memset(x, 0, o->count * 8);
    flags = PackFile_GetSizes(o);
    for (i = 0; i < o->count; i++) {
        if (flags[i]) {
            int j, id;
            const char *s;
            x[i].item = PackFile_GetData(o, i);
            x[i].item->tracks = MobAnim_GetTracks(x[i].item);
            for (j = 0; j < x[i].item->trackCount; j++) {
                x[i].item->tracks[j].keys = MobAnim_GetTrackKeys(x[i].item, j);
            }
            id = i;
            s = PackFile_GetName(o, i);
            if (s) id = atoi(s);
            x[i].id = id;
        } else {
            x[i].item = 0;
        }
    }
    o->id = a2;
    o->entries = x;
    return 1;
}
#ifdef __cplusplus
}
#endif
