#include "game/file_funcs.h"
#include "game/file_task_funcs.h"
#include "game/file_task_globals.h"

extern "C" void func_0897AC98(int);

void FileTask_CloseLoader(void)
{
    File_WaitClose(g_FileTaskLoader);
    func_0897AC98(g_FileTaskLoader);
}
