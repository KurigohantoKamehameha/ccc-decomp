#include "game/item_menu.h"
#include "game/item_menu_funcs.h"

extern "C" {
struct P {
    int a[6];
    unsigned char on;
};

extern struct ItemMenu *g_ItemMenu;

void ItemMenu_Start(void)
{
    struct ItemMenu *o = g_ItemMenu;
    if (o) {
        struct P p;
        p.a[0] = o->params.itemScroll;
        p.a[1] = o->params.itemRow;
        p.a[2] = o->params.equipScroll;
        p.a[3] = o->params.equipRow;
        p.a[4] = o->params.f10;
        p.a[5] = o->params.f14;
        p.on = 1;
        ItemMenu_SetParam(((char *)&o->state), (const ItemMenuParams *)&p);
    }
}
}
