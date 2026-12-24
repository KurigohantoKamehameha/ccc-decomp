#include "game/chara_funcs.h"
#include "game/task_funcs.h"

extern "C" void *g_CharaTask;

void Chara_SetTaskEnabled(unsigned char a)
{
    if (g_CharaTask)
        Task_SetEnabled((Task *)g_CharaTask, a);
}
