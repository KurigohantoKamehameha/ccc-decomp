#include "game/item_menu_row_funcs.h"
#include "game/mem_funcs.h"
#include "game/surface_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void ItemMenuRow_Dtor(int arg0, int arg1)
{
    if (arg0 != 0) {
        Surface_Dtor((Surface *)(arg0 + 0xF0), 2);
        Surface_Dtor((Surface *)(arg0 + 0xA0), 2);
        Surface_Dtor((Surface *)(arg0 + 0x50), 2);
        Surface_Dtor((Surface *)arg0, 2);
        if (arg1 & 1) {
            Mem_Free((void *)(arg0));
        }
    }
}

#ifdef __cplusplus
}
#endif
