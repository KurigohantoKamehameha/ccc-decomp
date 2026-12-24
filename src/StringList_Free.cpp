#include "game/file_funcs.h"
#include "game/string_list_funcs.h"

void StringList_Free(int ptr)
{
    File_Free((void *)ptr);
}
