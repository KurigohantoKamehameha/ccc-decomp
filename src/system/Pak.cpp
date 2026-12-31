#include "game/addr.h"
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
#include "game/obj_file.h"
#include "game/obj_file_funcs.h"
#include "game/obj_file_globals.h"
#include "game/pak_funcs.h"
#include "game/pak_globals.h"
#include "game/pak_list_global_funcs.h"

extern "C" {
extern long long D_089BE708;
}

int Pak_IsIdle(void)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}

void Pak_Release(Addr name)
{
    ObjFileEntry *entry;
    entry = g_ObjFileList.first;
    while (entry != 0) {
        if (strcmp(entry->name, (const char *)name) == 0) {
            ObjFile_FreeBuffers(entry);
            ListLink_Remove((ListLink *)entry);
            ListLink_Dtor((ListLink *)entry, 0);
            Heap_FreeOrFail(Heap_Get(HEAP_GAME), entry);
            break;
        }
        entry = entry->next;
    }
}

int Pak_PendingCount(void)
{
    return DList_Count((DListNode *)((char *)&g_FileTaskList));
}

int Pak_Request(const char *name, unsigned int flags, int heap, void *(*create)(int, int), void (*release)(void *))
{
    char path[256];
    int size;
    ObjFileEntry *node;
    FileTask *task;
    if (FileTask_FindByBaseName(name))
        return 1;
    sprintf(path, "%s.pak", name);
    if (ObjFile_FindEntry(path))
        return 2;
    sprintf(path, "%s.cmp", name);
    node = (ObjFileEntry *)ObjFile_FindEntry(path);
    if (node) {
        void *data;
        int h;
        size = 0;
        data = Lz_Decode((unsigned char *)node->source.data, node->info.size, &size, create, (Addr)release);
        sprintf(path, "%s.pak", name);
        if (create && release)
            flags |= FILE_CUSTOM_MEMORY;
        h = File_PickHeap(heap, (Addr)path);
        ObjFile_CreatePackEntry(path, data, flags, size, h, create, release);
        return 1;
    }
    task = (FileTask *)FixedPool_Take(g_FileTaskPool);
    if (task) {
        DList_Init(&task->link);
        task->flags = 0;
        task->state = FILE_TASK_NEW;
        task->size = D_089BE708;
        task->data = 0;
        task->heap = -1;
        task->create = 0;
        task->release = 0;
        task->link.data = task;
        task->flags = flags;
        task->state = FILE_TASK_NEW;
        task->data = 0;
        if (create && release) {
            task->create = create;
            task->release = release;
            task->flags |= FILE_CUSTOM_MEMORY;
        }
        if (flags & FILE_EXACT_NAME)
            strcpy(task->name, name);
        else if (flags & FILE_COMPRESSED) {
            task->flags |= FILE_AT_HEAP_END;
            sprintf(task->name, "%s.cmp", name);
        } else {
            sprintf(task->name, "%s.pak", name);
            task->flags |= FILE_ADD_PAK_EXT;
        }
        task->heap = File_PickHeap(heap, (Addr)task->name);
        DList_InsertBefore(&g_FileTaskList, &task->link);
        return 1;
    }
    return 0;
}

Addr Pak_Open(const char *name, unsigned int flags, int heap, Addr create, Addr release)
{
    char path[0x100];
    int size;
    ObjFileEntry *entry;
    Addr data;
    int heapUsed;
    sprintf(path, "%s.cmp", name);
    entry = (ObjFileEntry *)ObjFile_FindEntry(path);
    if (entry) {
        size = 0;
        data = (Addr)Lz_Decode(
            (unsigned char *)entry->source.data, entry->info.size, &size, (void *(*)(int, int))create, release);
        sprintf(path, "%s.pak", name);
        if (create && release)
            flags |= FILE_CUSTOM_MEMORY;
        entry = (ObjFileEntry *)ObjFile_FindEntry(path);
        heapUsed = File_PickHeap(heap, (Addr)path);
        if (entry)
            ObjFile_ResetPackRefs(entry, (Addr)path, (void *)data, flags, size, heapUsed, (void *(*)(int, int))create,
                (void (*)(void *))release);
        else
            ObjFile_CreatePackEntry(
                path, (void *)data, flags, size, heapUsed, (void *(*)(int, int))create, (void (*)(void *))release);
        return data;
    }
    return 0;
}

void Pak_ReleaseByName(Addr name)
{
    FileTask_Cancel((FileTask *)FileTask_Find(name));
}

void PakListGlobal_Dtor(Addr entry, int flag)
{
    if (entry != 0) {
        ListLink_Dtor((ListLink *)entry, 0);
        if (flag & 1) {
            Heap_FreeOrFail(Heap_Get(HEAP_GAME), (void *)entry);
        }
    }
}
