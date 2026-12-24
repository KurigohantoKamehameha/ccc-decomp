#include "game/file_task.h"
#include "game/d_list_funcs.h"
#include "game/file_funcs.h"
#include "game/file_task_funcs.h"
#include "game/fixed_pool_funcs.h"
#include "game/libc_funcs.h"
#include "game/lz_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/pak_funcs.h"

extern "C" {
typedef struct Node {
    char p[0x10];
    void *data;
    int size;
} Node;

extern char D_089BE710[];
extern char D_089BE718[];
extern long long D_089BE708;
extern void *g_FileTaskPool;
extern DListNode g_FileTaskList;
Node *ObjFile_FindEntry(const char *);

int Pak_Request(const char *name, unsigned int flags, int heap, void *(*create)(int, int), void (*release)(void *))
{
    char path[256];
    int size;
    Node *n;
    FileTask *r;
    if (FileTask_FindByBaseName(name))
        return 1;
    sprintf(path, D_089BE710, name);
    if (ObjFile_FindEntry(path))
        return 2;
    sprintf(path, D_089BE718, name);
    n = ObjFile_FindEntry(path);
    if (n) {
        void *buf;
        int h;
        size = 0;
        buf = Lz_Decode((unsigned char *)n->data, n->size, &size, create, (int)release);
        sprintf(path, D_089BE710, name);
        if (create && release)
            flags |= 0x20000;
        h = File_PickHeap(heap, (int)path);
        ObjFile_CreatePackEntry(path, buf, flags, size, h, create, release);
        return 1;
    }
    r = (FileTask *)FixedPool_Take(g_FileTaskPool);
    if (r) {
        DList_Init(&r->link);
        r->flags = 0;
        r->state = 0;
        r->size = D_089BE708;
        r->data = 0;
        r->heap = -1;
        r->create = 0;
        r->release = 0;
        r->link.data = r;
        r->flags = flags;
        r->state = 0;
        r->data = 0;
        if (create && release) {
            r->create = create;
            r->release = release;
            r->flags |= 0x20000;
        }
        if (flags & 0x40)
            strcpy(r->name, name);
        else if (flags & 0x10) {
            r->flags |= 4;
            sprintf(r->name, D_089BE718, name);
        } else {
            sprintf(r->name, D_089BE710, name);
            r->flags |= 0x80;
        }
        r->heap = File_PickHeap(heap, (int)r->name);
        DList_InsertBefore(&g_FileTaskList, &r->link);
        return 1;
    }
    return 0;
}
}
