#include "game/d_list_funcs.h"
#include "game/file_task_funcs.h"
#include "game/fixed_pool_funcs.h"
#include "game/file_task_globals.h"

extern "C" void func_0897AA14(int *);
extern "C" void func_0897C4D0(int, int);

void FileTask_InitQueue(void)
{
    g_FileTaskPool = FixedPool_New(0x70, 0x20);
    DList_Init((DListNode *)((char *)&g_FileTaskList));
    func_0897AA14(&g_FileTaskLoader);
    func_0897C4D0(g_FileTaskLoader, 2);
}
