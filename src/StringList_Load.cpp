#include "game/file_funcs.h"
#include "game/string_list_funcs.h"

void StringList_Load(char *name)
{
    int *r = (int *)File_Load(name, 0, 0, -1, 0, 0);
    r[1] = (int)(r + 2);
}
