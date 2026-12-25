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
extern long long D_089BE708;
}

int Pak_IsIdle(void)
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
    Node *node;
    FileTask *task;
    if (FileTask_FindByBaseName(name))
        return 1;
    sprintf(path, D_089BE710, name);
    if (ObjFile_FindEntry(path))
        return 2;
    sprintf(path, D_089BE718, name);
    node = (Node *)ObjFile_FindEntry(path);
    if (node) {
        void *buf;
        int h;
        size = 0;
        buf = Lz_Decode((unsigned char *)node->data, node->size, &size, create, (int)release);
        sprintf(path, D_089BE710, name);
        if (create && release)
            flags |= 0x20000;
        h = File_PickHeap(heap, (int)path);
        ObjFile_CreatePackEntry(path, buf, flags, size, h, create, release);
        return 1;
    }
    task = (FileTask *)FixedPool_Take(g_FileTaskPool);
    if (task) {
        DList_Init(&task->link);
        task->flags = 0;
        task->state = 0;
        task->size = D_089BE708;
        task->data = 0;
        task->heap = -1;
        task->create = 0;
        task->release = 0;
        task->link.data = task;
        task->flags = flags;
        task->state = 0;
        task->data = 0;
        if (create && release) {
            task->create = create;
            task->release = release;
            task->flags |= 0x20000;
        }
        if (flags & 0x40)
            strcpy(task->name, name);
        else if (flags & 0x10) {
            task->flags |= 4;
            sprintf(task->name, D_089BE718, name);
        } else {
            sprintf(task->name, D_089BE710, name);
            task->flags |= 0x80;
        }
        task->heap = File_PickHeap(heap, (int)task->name);
        DList_InsertBefore(&g_FileTaskList, &task->link);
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
    Ent *entry;
    int r;
    int m;
    sprintf(path, D_089BE718, name);
    entry = (Ent *)ObjFile_FindEntry(path);
    if (entry) {
        size = 0;
        r = (int)Lz_Decode((unsigned char *)entry->data, entry->length, &size, (void *(*)(int, int))a, b);
        sprintf(path, D_089BE710, name);
        if (a && b)
            flags |= 0x20000;
        entry = (Ent *)ObjFile_FindEntry(path);
        m = File_PickHeap(mode, (int)path);
        if (entry)
            ObjFile_ResetPackRefs((ObjFileEntry *)entry, (int)path, (void *)r, flags, size, m, (void *(*)(int, int))a,
                (void (*)(void *))b);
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
