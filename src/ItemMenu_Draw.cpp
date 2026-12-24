#include "game/layout.h"
#include "game/item_menu.h"

extern "C" {
struct L {
    char d[0x50];
};

void ItemMenu_DrawDetail(void);
void Layout_Draw(Layout *);
void MenuIndicator_Draw(void *);
void ScrollBar_Draw(void *);
void ItemMenu_DrawList(struct ItemMenu *);
void Surface_Draw(struct L *);

void ItemMenu_Draw(struct ItemMenu *o)
{
    int i;
    ItemMenu_DrawDetail();
    Layout_Draw(&o->layout);
    MenuIndicator_Draw(((char *)&o->indicator));
    ScrollBar_Draw(((char *)&o->scrollBar));
    ItemMenu_DrawList(o);
    {
        int j;
        for (j = 0; j < 6; j++) {
            Surface_Draw((L *)&o->rows[j].icon);
            Surface_Draw((L *)&o->rows[j].surfaceF0);
            Surface_Draw((L *)&o->rows[j].icon2);
            Surface_Draw((L *)&o->rows[j].equippedMark);
        }
    }
    for (i = 0; i < 2; i++) {
        Surface_Draw((L *)&o->icons[i].surface0);
        Surface_Draw((L *)&o->icons[i].surface50);
    }
}
}
