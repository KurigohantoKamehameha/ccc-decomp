#include "game/save.h"
#include "game/file_task.h"

extern "C" {
void Binder_UpdateSwitch(void);
int Binder_IsSwitching(void);
int Binder_CheckLoader(void);
void Binder_FallBackToDisc(void);
char *strcpy(char *, const char *);
int Binder_GetFileSize(char *, long long *);
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);
void *Heap_NewTaggedOrFail(void *, int, int, int, const char *, int);
int Binder_LoadFile(int, char *, long long, long long, void *, long long);
int func_0897C300(int, int *);
int Binder_IsDiscReady(void);
void ObjFile_CreateEntry(FileTask *, void *, int, int, int);
void ObjFile_CreateBufferEntry(FileTask *, void *, int, int, int);
void ObjFile_CreatePackEntry(FileTask *, void *, int, int, int, void *(*)(int, int), void (*)(void *));
void DList_Remove(void *);
void FixedPool_Return(int, void *);
void func_0897C1E8(int);
void FileTask_Remove(FileTask *);
void func_0896E640(void);
extern DListNode g_FileTaskList;
extern int g_FileTaskPool, g_FileTaskLoader;
extern const long long D_089BE708;
extern const char D_089BE720[1];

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
            Binder_GetFileSize(path, &t->size);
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
            if (Binder_LoadFile(g_FileTaskLoader, path, D_089BE708, t->size, t->data, t->size))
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
                ObjFile_CreateEntry(t, t->data, t->flags, (int)t->size, t->heap);
            else if (t->flags & 0x10)
                ObjFile_CreateBufferEntry(t, t->data, t->flags, (int)t->size, t->heap);
            else
                ObjFile_CreatePackEntry(t, t->data, t->flags, (int)t->size, t->heap, t->create, t->release);
            DList_Remove(&t->link);
            FixedPool_Return(g_FileTaskPool, t);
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
}
