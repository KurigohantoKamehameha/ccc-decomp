struct P { int a[6]; unsigned char on; };
struct O { char p[0xA8C]; char fA8C[0x14]; int fAA0[6]; };
extern struct O *g_ItemMenu;
void ItemMenu_SetParam(void *, struct P *);
void ItemMenu_Start(void){ struct O *o = g_ItemMenu; if (o) { struct P p; p.a[0] = o->fAA0[0]; p.a[1] = o->fAA0[1]; p.a[2] = o->fAA0[2]; p.a[3] = o->fAA0[3]; p.a[4] = o->fAA0[4]; p.a[5] = o->fAA0[5]; p.on = 1; ItemMenu_SetParam(o->fA8C, &p); } }
