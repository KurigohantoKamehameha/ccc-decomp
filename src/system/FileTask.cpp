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

extern "C" {
extern void func_0897AA14(int *);
extern void func_0897C4D0(int, int);
extern void func_0897AC98(int);
int func_0897C300(int, int *);
void func_0897C1E8(int);
void func_0896E640(void);
extern const long long D_089BE708;
extern const char D_089BE720[1];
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
        if (!(fileTask->flags & 0x10) && fileTask->data)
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
        if (task->state != 0x32 && task->state != 0x33) {
            char buf[0x100];
            Path_StripExt((const char *)task, buf);
            if (strcmp(buf, name) == 0)
                return task;
        }
    }
    return 0;
}

#define NULL 0

void *FileTask_Find(int arg0)
{
    int temp_a0;
    void *temp_s3;
    void *var_s4;

    var_s4 = (*(void **)((char *)(&g_FileTaskList) + 4));
    if (var_s4 != &g_FileTaskList) {
    loop_2:
        temp_s3 = (*(void **)((char *)var_s4 + 0));
        temp_a0 = (*(int *)((char *)temp_s3 + 0x44));
        if ((temp_a0 == 0x32) || (temp_a0 == 0x33) || (strcmp((const char *)temp_s3, (const char *)arg0) != 0)) {
            var_s4 = (*(void **)((char *)var_s4 + 4));
            if (var_s4 == &g_FileTaskList) {
                return NULL;
            }
            goto loop_2;
        }
        return temp_s3;
    }
    return NULL;
}

int FileTask_Cancel(FileTask *fileTask)
{
    if (fileTask) {
        if (fileTask->state != 0x32 && fileTask->state != 0x33) {
            if (fileTask->state == 0x14)
                fileTask->state = 0x32;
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
        int st, st2;
        strcpy(path, task->name);
        switch ((int)task->state) {
        case 0:
            Binder_GetFileSize((int)path, (int)&task->size);
            if (task->flags & 0x10)
                task->data = Heap_NewTaggedOrFail(Heap_Get(task->heap), (int)task->size, 3, 0x10, D_089BE720, 0xF7);
            else if (task->flags & 4)
                task->data = Heap_NewTaggedOrFail(Heap_Get(task->heap), (int)task->size, 3, 0x10, D_089BE720, 0xFE);
            else
                task->data = Heap_NewOrFail(Heap_Get(task->heap), (int)task->size, 3, 0x10, D_089BE720, 0x104);
            if (!task->data)
                break;
            task->state = 0xA;
        case 0xA:
            if (Binder_LoadFile(
                    (void *)g_FileTaskLoader, (int)path, D_089BE708, task->size, (int)task->data, task->size))
                break;
            task->state = 0x14;
        case 0x14:
            func_0897C300(g_FileTaskLoader, &st);
            if (st == 2)
                task->state = 0x1E;
            else if (st == 3)
                task->state = 0xA;
            if ((int)task->state != 0x1E)
                break;
        case 0x1E:
            if (!Binder_IsDiscReady())
                break;
            task->state = 0x28;
        case 0x28: {
            if (task->flags & 0x40)
                ObjFile_CreateEntry((const char *)task, (int)task->data, task->flags, (int)task->size, task->heap);
            else if (task->flags & 0x10)
                ObjFile_CreateBufferEntry(
                    (const char *)task, (int)task->data, task->flags, (int)task->size, task->heap);
            else
                ObjFile_CreatePackEntry((const char *)task, task->data, task->flags, (int)task->size, task->heap,
                    task->create, task->release);
            DList_Remove(&task->link);
            FixedPool_Return((char *)g_FileTaskPool, task);
            break;
        }
        case 0x32:
            func_0897C1E8(g_FileTaskLoader);
            task->state = 0x33;
        case 0x33:
            func_0897C300(g_FileTaskLoader, &st2);
            if (st2)
                break;
            FileTask_Remove(task);
            break;
        }
    }
    func_0896E640();
}
