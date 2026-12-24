#include "game/layout_res_globals.h"

struct Script;
extern "C" {
typedef struct El {
    char p[0x50];
    int reg0;
    int reg1;
    char q[0xE0 - 0x58];
} El;

typedef struct Res {
    int id;
    int count;
    int *used;
    El *scripts;
    int partNames;
    int vars;
} Res;

int LayoutRes_ReturnCopy(int id, Script *copy)
{
    int i;
    Res *r;
    i = 0;
    r = (Res *)g_LayoutRes;
    do {
        if (r->id == id && r->scripts != 0)
            break;
        i++;
        r++;
    } while (i < 0x100);
    if (i == 0x100)
        return;
    {
        int j = 0;
        int n = r->count;
        for (; j < n; j++) {
            if (&r->scripts[j] == (void *)copy) {
                r->used[j] = 0;
                r->scripts[j].reg0 = 0;
                r->scripts[j].reg1 = 0;
                break;
            }
        }
    }
}
}
