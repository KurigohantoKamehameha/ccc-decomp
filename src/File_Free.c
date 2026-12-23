struct FileNode {
    int f0;
    struct FileNode *next;
    unsigned int flags;
    int ref;
    void *data;
    char pad0[0x58 - 0x14];
    int *refs;
    int f5C;
    int count;
    int heap_id;
};
struct FileList { int f0; struct FileNode *head; };
extern struct FileList g_ObjFileList;
void *PackFile_GetData(void *, int);
void *Heap_Get(int);
void Heap_FreeOrFail(void *, void *);
void ListLink_Remove(struct FileNode *);
void ListLink_Dtor(struct FileNode *, int);
int File_Free(void *ptr) {
    struct FileNode *n = g_ObjFileList.head;
    while (n) {
        if (n->flags & 1) {
            int i;
            for (i = 0; i < n->count; i++) {
                if (ptr == PackFile_GetData(&n->f5C, i)) {
                    n->refs[i]--;
                    if (n->refs[i] == 0) goto ret0;
                    return 1;
                }
            }
        } else if (ptr == n->data) {
            n->ref--;
            if (n->ref == 0) {
                Heap_FreeOrFail(Heap_Get(n->heap_id), ptr);
                ListLink_Remove(n);
                ListLink_Dtor(n, 0);
                Heap_FreeOrFail(Heap_Get(3), n);
            ret0:
                return 0;
            }
            return 1;
        }
        n = n->next;
    }
    return -1;
}
