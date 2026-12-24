#include "game/layout.h"
#include "game/item_menu.h"
#include "game/item_menu_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/surface_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
struct L {
    char d[0x50];
};

void ItemMenu_DrawDetail(void);
void MenuIndicator_Draw(void *);

void ItemMenu_Draw(ItemMenu *itemMenu)
{
    int i;
    ItemMenu_DrawDetail();
    Layout_Draw(&itemMenu->layout);
    MenuIndicator_Draw(((char *)&itemMenu->indicator));
    ScrollBar_Draw(&itemMenu->scrollBar);
    ItemMenu_DrawList(itemMenu);
    {
        int j;
        for (j = 0; j < 6; j++) {
            Surface_Draw((Surface *)((L *)&itemMenu->rows[j].icon));
            Surface_Draw((Surface *)((L *)&itemMenu->rows[j].surfaceF0));
            Surface_Draw((Surface *)((L *)&itemMenu->rows[j].icon2));
            Surface_Draw((Surface *)((L *)&itemMenu->rows[j].equippedMark));
        }
    }
    for (i = 0; i < 2; i++) {
        Surface_Draw((Surface *)((L *)&itemMenu->icons[i].surface0));
        Surface_Draw((Surface *)((L *)&itemMenu->icons[i].surface50));
    }
}
}
