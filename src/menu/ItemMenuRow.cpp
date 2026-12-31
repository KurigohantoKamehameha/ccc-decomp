#include "game/addr.h"
#include "game/item_menu_row_funcs.h"
#include "game/mem_funcs.h"
#include "game/surface_funcs.h"

Addr ItemMenuRow_Ctor(Addr row)
{
    Surface_Ctor((Surface *)row);
    Surface_Ctor((Surface *)(void *)(row + 0x50));
    Surface_Ctor((Surface *)(void *)(row + 0xA0));
    Surface_Ctor((Surface *)(void *)(row + 0xF0));
    return row;
}

void ItemMenuRow_Dtor(Addr row, int mode)
{
    if (row != 0) {
        Surface_Dtor((Surface *)(row + 0xF0), 2);
        Surface_Dtor((Surface *)(row + 0xA0), 2);
        Surface_Dtor((Surface *)(row + 0x50), 2);
        Surface_Dtor((Surface *)row, 2);
        if (mode & 1) {
            Mem_Free((void *)(row));
        }
    }
}
