#include "game/flag_funcs.h"
#include "game/shop_funcs.h"
#include "game/var_funcs.h"

extern "C" {
struct E {
    char p[0x10];
    short no[2], yes[2], var, value;
};

struct L {
    char p[0xC];
    E *list;
    int count;
};

extern L g_ShopFiles;
}

int Shop_IsEntryAvailable(void *self, int index)
{
    int count = g_ShopFiles.count;
    E *e = g_ShopFiles.list;
    if (index < 0 || index >= count)
        return 0;
    E *p = &e[index];
    int total = 0;
    int on = 0;
    for (unsigned int i = 0; i < 2; i++) {
        if (p->yes[i] >= 0) {
            if (Flag_Get(p->yes[i]))
                on++;
            total++;
        }
    }
    if (total) {
        if (on == total)
            return 0;
    }
    if (p->var >= 0) {
        if (Var_Get(p->var) != p->value)
            return 0;
    }
    {
        total = 0;
        int on = 0;
        for (unsigned int i = 0; i < 2; i++) {
            if (p->no[i] >= 0) {
                if (Flag_Get(p->no[i]))
                    on++;
                total++;
            }
        }
        if (total)
            return on == total;
        return 1;
    }
}
