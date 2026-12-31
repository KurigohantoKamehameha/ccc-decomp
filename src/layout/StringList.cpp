#include "game/ref.h"
#include "game/addr.h"
#include "game/string_list.h"
#include "game/file_funcs.h"
#include "game/string_list_funcs.h"

Addr StringList_Load(char *name)
{
    int *r = (int *)File_Load(name, 0, 0, -1, 0, 0);
    r[1] = (Addr)(r + 2);
    return (Addr)r;
}

void StringList_Free(Addr ptr)
{
    File_Free((void *)ptr);
}

char *StringList_Get(StringList *list, int index)
{
    if (index < list->count) {
        return list->entries[index].text;
    }
    return 0;
}

struct E {
    int key;
    char data[0x40];
};

struct L {
    int n;
    REF(struct E) e;
};

const char *StringList_Find(void *list, int key)
{
    for (int i = 0; i < ((L *)list)->n; i++)
        if (((L *)list)->e[i].key == key)
            return ((L *)list)->e[i].data;
    return 0;
}
