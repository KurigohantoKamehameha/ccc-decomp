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
    DListNode *n;
    for (n = g_FileTaskList.next; n != &g_FileTaskList; n = n->next) {
        FileTask *o = (FileTask *)n->data;
        if (o->state != 0x32 && o->state != 0x33) {
            char buf[0x100];
            Path_StripExt((const char *)o, buf);
            if (strcmp(buf, name) == 0)
                return o;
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
    DListNode *n = g_FileTaskList.next;
    if (n != &g_FileTaskList) {
        FileTask *t = (FileTask *)n->data;
        char path[0x100];
        int st, st2;
        strcpy(path, t->name);
        switch ((int)t->state) {
        case 0:
            Binder_GetFileSize((int)path, (int)&t->size);
            if (t->flags & 0x10)
                t->data = Heap_NewTaggedOrFail(Heap_Get(t->heap), (int)t->size, 3, 0x10, D_089BE720, 0xF7);
            else if (t->flags & 4)
                t->data = Heap_NewTaggedOrFail(Heap_Get(t->heap), (int)t->size, 3, 0x10, D_089BE720, 0xFE);
            else
                t->data = Heap_NewOrFail(Heap_Get(t->heap), (int)t->size, 3, 0x10, D_089BE720, 0x104);
            if (!t->data)
                break;
            t->state = 0xA;
        case 0xA:
            if (Binder_LoadFile((void *)g_FileTaskLoader, (int)path, D_089BE708, t->size, (int)t->data, t->size))
                break;
            t->state = 0x14;
        case 0x14:
            func_0897C300(g_FileTaskLoader, &st);
            if (st == 2)
                t->state = 0x1E;
            else if (st == 3)
                t->state = 0xA;
            if ((int)t->state != 0x1E)
                break;
        case 0x1E:
            if (!Binder_IsDiscReady())
                break;
            t->state = 0x28;
        case 0x28: {
            if (t->flags & 0x40)
                ObjFile_CreateEntry((const char *)t, (int)t->data, t->flags, (int)t->size, t->heap);
            else if (t->flags & 0x10)
                ObjFile_CreateBufferEntry((const char *)t, (int)t->data, t->flags, (int)t->size, t->heap);
            else
                ObjFile_CreatePackEntry(
                    (const char *)t, t->data, t->flags, (int)t->size, t->heap, t->create, t->release);
            DList_Remove(&t->link);
            FixedPool_Return((char *)g_FileTaskPool, t);
            break;
        }
        case 0x32:
            func_0897C1E8(g_FileTaskLoader);
            t->state = 0x33;
        case 0x33:
            func_0897C300(g_FileTaskLoader, &st2);
            if (st2)
                break;
            FileTask_Remove(t);
            break;
        }
    }
    func_0896E640();
}
