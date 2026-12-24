#include "game/item_menu.h"

struct P { int a[6]; unsigned char on; };

extern struct ItemMenu *g_ItemMenu;
void ItemMenu_SetParam(void *, struct P *);
void ItemMenu_Start(void){ struct ItemMenu *o = g_ItemMenu; if (o) { struct P p; p.a[0] = o->params.f0; p.a[1] = o->params.f4; p.a[2] = o->params.f8; p.a[3] = o->params.fC; p.a[4] = o->params.f10; p.a[5] = o->params.f14; p.on = 1; ItemMenu_SetParam(((char *)&o->state), &p); } }
