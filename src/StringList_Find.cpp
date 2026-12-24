#include "game/string_list_funcs.h"

struct E {
    int key;
    char data[0x40];
};

struct L {
    int n;
    struct E *e;
};

const char *StringList_Find(void *l, int k)
{
    for (int i = 0; i < ((L *)l)->n; i++)
        if (((L *)l)->e[i].key == k)
            return ((L *)l)->e[i].data;
    return 0;
}
