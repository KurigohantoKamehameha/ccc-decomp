#include "game/file_funcs.h"
#include "game/nav_grid_funcs.h"

void NavGrid_Free(int a)
{
    File_Free((void *)a);
}
