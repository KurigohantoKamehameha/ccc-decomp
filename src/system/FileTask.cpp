#include "game/addr.h"
#include "game/file_task.h"
#include "game/binder_funcs.h"
#include "game/d_list_funcs.h"
#include "game/file_funcs.h"
#include "game/file_task_funcs.h"
#include "game/file_task_globals.h"
#include "game/fixed_pool_funcs.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/path_funcs.h"
#include "game/save.h"
#ifdef CCC_BIG_ENDIAN
#include "turn.h"
#endif

extern "C" {
extern void func_0897AA14(int *);
extern void func_0897C4D0(int, int);
extern void func_0897AC98(Addr);
int func_0897C300(Addr, int *);
void func_0897C1E8(Addr);
void func_0896E640(void);
extern const long long D_089BE708;
}

void FileTask_InitQueue(void)
{
    g_FileTaskPool = FixedPool_New(0x70, 0x20);
    DList_Init((DListNode *)((char *)&g_FileTaskList));
    func_0897AA14(&g_FileTaskLoader);
    func_0897C4D0(g_FileTaskLoader, 2);
}

void FileTask_CloseLoader(void)
{
    File_WaitClose(g_FileTaskLoader);
    func_0897AC98(g_FileTaskLoader);
}

void FileTask_Remove(FileTask *fileTask)
{
    if (fileTask) {
        if (!(fileTask->flags & FILE_COMPRESSED) && fileTask->data)
            Heap_FreeOrFail(Heap_Get(fileTask->heap), fileTask->data);
        fileTask->data = 0;
        DList_Remove(&fileTask->link);
        FixedPool_Return((char *)g_FileTaskPool, fileTask);
    }
}

FileTask *FileTask_FindByBaseName(const char *name)
{
    DListNode *node;
    for (node = g_FileTaskList.next; node != &g_FileTaskList; node = node->next) {
        FileTask *task = (FileTask *)node->data;
        if (task->state != FILE_TASK_CANCEL && task->state != FILE_TASK_CANCELLING) {
            char buf[0x100];
            Path_StripExt((const char *)task, buf);
            if (strcmp(buf, name) == 0)
                return task;
        }
    }
    return 0;
}

void *FileTask_Find(Addr name)
{
    DListNode *node;
    FileTask *task;

    node = g_FileTaskList.next;
    while (node != &g_FileTaskList) {
        task = (FileTask *)node->data;
        if ((task->state != FILE_TASK_CANCEL) && (task->state != FILE_TASK_CANCELLING) &&
            (strcmp(task->name, (const char *)name) == 0)) {
            return task;
        }
        node = node->next;
    }
    return 0;
}

int FileTask_Cancel(FileTask *fileTask)
{
    if (fileTask) {
        if (fileTask->state != FILE_TASK_CANCEL && fileTask->state != FILE_TASK_CANCELLING) {
            if (fileTask->state == FILE_TASK_READING)
                fileTask->state = FILE_TASK_CANCEL;
            else
                FileTask_Remove(fileTask);
            return 1;
        }
    }
    return 0;
}

void FileTask_Update(void)
{
    Binder_UpdateSwitch();
    if (Binder_IsSwitching())
        return;
    if (Binder_CheckLoader()) {
        Binder_FallBackToDisc();
        g_Save.config.useSavedData = 0;
        return;
    }
    DListNode *node = g_FileTaskList.next;
    if (node != &g_FileTaskList) {
        FileTask *task = (FileTask *)node->data;
        char path[0x100];
        int state, st2;
        strcpy(path, task->name);
        switch ((int)task->state) {
        case FILE_TASK_NEW:
            Binder_GetFileSize((Addr)path, (Addr)&task->size);
#ifdef CCC_PORT
            // A missing file has the size -1, and that much memory would be cleared.
            if (task->size < 0)
                break;
#endif
            if (task->flags & FILE_COMPRESSED)
                task->data = Heap_NewTaggedOrFail(Heap_Get(task->heap), (int)task->size, 3, 0x10,
                    "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objftask.cpp", 0xF7);
            else if (task->flags & FILE_AT_HEAP_END)
                task->data = Heap_NewTaggedOrFail(Heap_Get(task->heap), (int)task->size, 3, 0x10,
                    "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objftask.cpp", 0xFE);
            else
                task->data = Heap_NewOrFail(Heap_Get(task->heap), (int)task->size, 3, 0x10,
                    "p:/Game2/Fate/Fate/IePSPlib/System/ielib_objftask.cpp", 0x104);
            if (!task->data)
                break;
            task->state = FILE_TASK_READ;
        case FILE_TASK_READ:
            if (Binder_LoadFile((void *)AS_POINTER(g_FileTaskLoader), (Addr)path, D_089BE708, task->size,
                    (Addr)task->data, task->size))
                break;
            task->state = FILE_TASK_READING;
        case FILE_TASK_READING:
            func_0897C300(g_FileTaskLoader, &state);
            if (state == CRI_LOADER_COMPLETE)
                task->state = FILE_TASK_LOADED;
            else if (state == CRI_LOADER_ERROR)
                task->state = FILE_TASK_READ;
            if ((int)task->state != FILE_TASK_LOADED)
                break;
        case FILE_TASK_LOADED:
            if (!Binder_IsDiscReady())
                break;
#ifdef CCC_BIG_ENDIAN
            Turn_File(path, task->data, (int)task->size);
#endif
            task->state = FILE_TASK_REGISTER;
        case FILE_TASK_REGISTER: {
            if (task->flags & FILE_EXACT_NAME)
                ObjFile_CreateEntry((const char *)task, (Addr)task->data, task->flags, (int)task->size, task->heap);
            else if (task->flags & FILE_COMPRESSED)
                ObjFile_CreateBufferEntry(
                    (const char *)task, (Addr)task->data, task->flags, (int)task->size, task->heap);
            else
                ObjFile_CreatePackEntry((const char *)task, task->data, task->flags, (int)task->size, task->heap,
                    task->create, task->release);
            DList_Remove(&task->link);
            FixedPool_Return((char *)g_FileTaskPool, task);
            break;
        }
        case FILE_TASK_CANCEL:
            func_0897C1E8(g_FileTaskLoader);
            task->state = FILE_TASK_CANCELLING;
        case FILE_TASK_CANCELLING:
            func_0897C300(g_FileTaskLoader, &st2);
            if (st2)
                break;
            FileTask_Remove(task);
            break;
        }
    }
    func_0896E640();
}
