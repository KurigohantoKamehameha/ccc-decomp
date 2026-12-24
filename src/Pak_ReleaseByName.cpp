#include "game/file_task_funcs.h"
#include "game/pak_funcs.h"

void Pak_ReleaseByName(int x)
{
    FileTask_Cancel((FileTask *)FileTask_Find(x));
}
