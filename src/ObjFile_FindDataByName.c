typedef struct Pack { void *f0; int count; } Pack;
typedef struct Node {
    int f0;
    struct Node *next;
    unsigned int flags;
    int refs;
    void *data;
    int size;
    char name[0x40];
    int *packRefs;
    Pack pack;
} Node;
typedef struct List { int f0; Node *first; } List;
extern List g_ObjFileList;
int strcmp(const char *, const char *);
const char *PackFile_GetName(Pack *, int);
int PackFile_GetSize(Pack *, int);
void *PackFile_GetData(Pack *, int);
void *ObjFile_FindDataByName(const char *name, int ref, int *size)
{
    Node *n;
    for (n = g_ObjFileList.first; n; n = n->next) {
        if (n->flags & 1) {
            int i;
            for (i = 0; i < n->pack.count; i++) {
                const char *s = PackFile_GetName(&n->pack, i);
                if (s && strcmp(name, s) == 0) {
                    if (ref) n->packRefs[i]++;
                    if (size) *size = PackFile_GetSize(&n->pack, i);
                    return PackFile_GetData(&n->pack, i);
                }
            }
        } else if (strcmp(name, n->name) == 0) {
            if (ref) n->refs++;
            if (size) *size = n->size;
            return n->data;
        }
    }
    return 0;
}
