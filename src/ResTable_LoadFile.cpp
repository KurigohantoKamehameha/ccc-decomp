#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    int f0;
    int f4;
} Sub8E5;
typedef struct {
    int f0;
    int f4;
    int f8;
    Sub8E5 *fC;
} Item8E5;
typedef struct {
    int id;
    Item8E5 *item;
} Entry8E5;
typedef struct {
    int f0;
    int f4;
    int f8;
    Entry8E5 *fC;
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
    o->f0 = File_Load(path, 0, 0, -1, 0, 0);
    if (!o->f0) return 0;
    o->f8 = PackFile_GetCount(o);
    x = (Entry8E5 *)Mem_NewArray(o->f8 * 8);
    memset(x, 0, o->f8 * 8);
    flags = PackFile_GetSizes(o);
    for (i = 0; i < o->f8; i++) {
        if (flags[i]) {
            int j, id;
            const char *s;
            x[i].item = PackFile_GetData(o, i);
            x[i].item->fC = MobAnim_GetTracks(x[i].item);
            for (j = 0; j < x[i].item->f4; j++) {
                x[i].item->fC[j].f4 = MobAnim_GetTrackKeys(x[i].item, j);
            }
            id = i;
            s = PackFile_GetName(o, i);
            if (s) id = atoi(s);
            x[i].id = id;
        } else {
            x[i].item = 0;
        }
    }
    o->f4 = a2;
    o->fC = x;
    return 1;
}
#ifdef __cplusplus
}
#endif
