typedef struct N { int pad0; struct N *next; unsigned int flags; int value; int key; char pad[0x58 - 0x14]; int *values; void *names; int count; } N;
typedef struct G { int pad; N *head; } G;
extern G g_ObjFileList;
int PackFile_GetData(void *, int);
int ObjFile_FindValueByKey(int key)
{
    N *n;
    for (n = g_ObjFileList.head; n != 0; n = n->next) {
        if (n->flags & 1) {
            int i;
            for (i = 0; i < n->count; i++) {
                if (key == PackFile_GetData(&n->names, i)) return n->values[i];
            }
        } else if (key == n->key) {
            return n->value;
        }
    }
    return -1;
}
