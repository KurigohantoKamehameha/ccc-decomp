#include "game/d_list_funcs.h"
#include "game/file_funcs.h"
#include "game/file_task.h"
#include "game/file_task_funcs.h"
#include "game/file_task_globals.h"
#include "game/fixed_pool_funcs.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/list_link_funcs.h"
#include "game/lz_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/obj_file_globals.h"
#include "game/pak_funcs.h"
#include "game/pak_globals.h"

extern "C" {
extern int Pak_PendingCount();
extern long long D_089BE708;
}

extern int Pak_IsIdle(void)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}

void Pak_Release(int arg0)
{
    void *var_a0;
    void *var_s1;
    var_s1 = *((void **)(((signed char *)(&g_ObjFileList)) + 4));
    if (var_s1 != 0) {
        var_a0 = (void *)(((signed char *)var_s1) + 0x18);
    loop_2:
        if (!(strcmp((const char *)var_a0, (const char *)arg0) != 0)) {
            ObjFile_FreeBuffers((ObjFileEntry *)var_s1);
            ListLink_Remove((ListLink *)var_s1);
            ListLink_Dtor((ObjFileEntry *)var_s1, 0);
            Heap_FreeOrFail(Heap_Get(3), var_s1);
        } else {
            var_s1 = *((void **)(((signed char *)var_s1) + 4));
            var_a0 = (void *)(((signed char *)var_s1) + 0x18);
            if (var_s1 == 0) {
            } else {
                goto loop_2;
            }
        }
    }
}

int Pak_PendingCount(void)
{
    return DList_Count((DListNode *)((char *)&g_FileTaskList));
}

typedef struct Node {
    char p[0x10];
    void *data;
    int size;
} Node;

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
    n = (Node *)ObjFile_FindEntry(path);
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

typedef struct Ent {
    char pad[0x10];
    int data;
    int length;
} Ent;

int Pak_Open(const char *name, unsigned int flags, int mode, int a, int b)
{
    char path[0x100];
    int size;
    Ent *e;
    int r;
    int m;
    sprintf(path, D_089BE718, name);
    e = (Ent *)ObjFile_FindEntry(path);
    if (e) {
        size = 0;
        r = (int)Lz_Decode((unsigned char *)e->data, e->length, &size, (void *(*)(int, int))a, b);
        sprintf(path, D_089BE710, name);
        if (a && b)
            flags |= 0x20000;
        e = (Ent *)ObjFile_FindEntry(path);
        m = File_PickHeap(mode, (int)path);
        if (e)
            ObjFile_ResetPackRefs(
                (ObjFileEntry *)e, (int)path, (void *)r, flags, size, m, (void *(*)(int, int))a, (void (*)(void *))b);
        else
            ObjFile_CreatePackEntry(path, (void *)r, flags, size, m, (void *(*)(int, int))a, (void (*)(void *))b);
        return r;
    }
    return 0;
}

void Pak_ReleaseByName(int x)
{
    FileTask_Cancel((FileTask *)FileTask_Find(x));
}
