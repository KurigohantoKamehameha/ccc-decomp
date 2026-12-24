#include "game/item_param.h"

extern "C" {

extern int Item_GetIconKind(void);

int Item_GetIconImage(int arg0, int arg1)
{
    int r = -1;
    switch (Item_GetIconKind()) {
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
