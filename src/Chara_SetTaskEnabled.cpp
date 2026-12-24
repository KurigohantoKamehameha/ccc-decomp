#include "game/chara_funcs.h"
#include "game/task_funcs.h"
#include "game/chara_globals.h"

void Chara_SetTaskEnabled(unsigned char a)
{
    if (g_CharaTask)
        Task_SetEnabled((Task *)g_CharaTask, a);
}
