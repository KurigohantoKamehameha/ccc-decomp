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
extern List D_08B6C3E0;
int strcmp(const char *, const char *);
const char *func_088F0230(Pack *, int);
int func_088F0124(Pack *, int);
void *func_088F0138(Pack *, int);
void *ObjFile_FindDataByName(const char *name, int ref, int *size)
{
    Node *n;
    for (n = D_08B6C3E0.first; n; n = n->next) {
        if (n->flags & 1) {
            int i;
            for (i = 0; i < n->pack.count; i++) {
                const char *s = func_088F0230(&n->pack, i);
                if (s && strcmp(name, s) == 0) {
                    if (ref) n->packRefs[i]++;
                    if (size) *size = func_088F0124(&n->pack, i);
                    return func_088F0138(&n->pack, i);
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
