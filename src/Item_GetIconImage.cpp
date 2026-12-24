#include "game/item_param.h"
#include "game/item_funcs.h"

extern "C" {
int Item_GetIconImage(int arg0, int arg1)
{
    int r = -1;
    switch (Item_GetIconKind(arg0, arg1)) {
    case 1:
        r = 0x1340006;
        break;
    case 2:
        r = 0x1340005;
        break;
    case 3:
        r = 0x1340008;
        break;
    case 4:
        r = 0x1340007;
        break;
    case 5:
        r = 0x1340009;
        break;
    }
    return r;
}
}
