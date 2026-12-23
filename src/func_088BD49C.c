#include "game/funcs.h"
extern int *Item_GetOwnedInCategory(int, int, int *);
extern int func_088053BC(int, int, int), func_08805340(int, int, int);
int func_088BD49C(int mode)
{
    int count = 0;
    int total = Item_CountOwnedInCategory(2);
    int i = 0;
    int extra;

    for (; i < total; ++i) {
        extra = 0;
        int *item = Item_GetOwnedInCategory(i, 2, &extra);
        if (!item)
            continue;
        if (mode == 0) {
            if (func_088053BC(item[0], item[1], 0))
                ++count;
            else if (func_08805340(item[0], item[1], 0))
                ++count;
        } else if (mode == 1) {
            if (func_088053BC(item[0], item[1], 1))
                ++count;
            else if (func_08805340(item[0], item[1], 1))
                ++count;
        }
    }
    return count;
}
