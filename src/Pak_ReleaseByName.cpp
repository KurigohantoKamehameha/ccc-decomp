#include "game/file_task_funcs.h"
#include "game/pak_funcs.h"

int Pak_ReleaseByName(int x)
{
    return FileTask_Cancel((FileTask *)FileTask_Find(x));
}
