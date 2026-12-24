#include "game/layout.h"

struct L { char d[0x50]; };
struct Row { struct L a, b, c, d; };
struct Pair { struct L a, b; };
struct O { char p[0x50]; Layout layout; struct Row rows[6]; char q[0x830 - 0x830]; struct Pair pairs[2]; char r[0x970 - 0x970]; char indicator[0x80]; char scrollBar[4]; };
void ItemMenu_DrawDetail(void); void Layout_Draw(Layout *); void MenuIndicator_Draw(void *); void ScrollBar_Draw(void *); void ItemMenu_DrawList(struct O *); void Surface_Draw(struct L *);
void ItemMenu_Draw(struct O *o)
{
    int i;
    ItemMenu_DrawDetail();
    Layout_Draw(&o->layout);
    MenuIndicator_Draw(o->indicator);
    ScrollBar_Draw(o->scrollBar);
    ItemMenu_DrawList(o);
    {
        int j;
        for (j = 0; j < 6; j++) {
            Surface_Draw(&o->rows[j].a);
            Surface_Draw(&o->rows[j].d);
            Surface_Draw(&o->rows[j].b);
            Surface_Draw(&o->rows[j].c);
        }
    }
    for (i = 0; i < 2; i++) {
        Surface_Draw(&o->pairs[i].a);
        Surface_Draw(&o->pairs[i].b);
    }
}
