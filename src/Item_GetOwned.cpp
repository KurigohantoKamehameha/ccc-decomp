#include "game/item_funcs.h"

struct S1 {
    int value;
};

int Item_GetOwned(int p0, const ItemParam **itemParam, int *arg2)
{
    S1 *p1 = (S1 *)itemParam;
    int result = (int)Item_GetOwnedInCategory(p0, 2, arg2);
    if (result == 0) {
        return 0;
    }
    p1->value = result;
    return 1;
}
