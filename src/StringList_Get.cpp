#include "game/string_list.h"
#include "game/string_list_funcs.h"

char *StringList_Get(StringList *list, int index)
{
    if (index < list->count) {
        return list->entries[index].text;
    }
    return 0;
}
