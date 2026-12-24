#include "game/file_funcs.h"
#include "game/string_list_funcs.h"

int StringList_Free(int ptr, int b, int c, int d)
{
    return File_Free((void *)ptr);
}
