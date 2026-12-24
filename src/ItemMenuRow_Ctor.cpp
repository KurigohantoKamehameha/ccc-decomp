#include "game/item_menu_row_funcs.h"
#include "game/surface_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int ItemMenuRow_Ctor(int arg0)
{
    Surface_Ctor((Surface *)arg0);
    Surface_Ctor((Surface *)(void *)(arg0 + 0x50));
    Surface_Ctor((Surface *)(void *)(arg0 + 0xA0));
    Surface_Ctor((Surface *)(void *)(arg0 + 0xF0));
    return arg0;
}

#ifdef __cplusplus
}
#endif
