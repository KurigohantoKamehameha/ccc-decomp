#include "game/item_funcs.h"
#include "game/treasure_funcs.h"

extern "C" {
int Treasure_GetMessageKind(int a, int b, int c)
{
    switch (Item_GetIconKind(a, b)) {
    case 1:
        if (c) {
            return 3;
        }
        return 1;
    case 2:
        if (c) {
            return 6;
        }
        return 5;
    case 3:
        return 7;
    case 4:
        if (c) {
            return 9;
        }
        return 8;
    case 5:
        return 4;
    }
    return 2;
}
}
