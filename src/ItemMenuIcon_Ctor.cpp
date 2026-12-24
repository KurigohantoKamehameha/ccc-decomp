#include "game/item_menu_icon_funcs.h"
#include "game/surface_funcs.h"

int ItemMenuIcon_Ctor(int p0)
{
    Surface_Ctor((Surface *)p0);
    Surface_Ctor((Surface *)(int)((char *)p0 + 80));
    return p0;
}
