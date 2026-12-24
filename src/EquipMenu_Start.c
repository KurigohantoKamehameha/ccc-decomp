struct P { int a[6]; unsigned char b, c; };
struct O { char p[0x8EC]; char f8EC[0x14]; struct P f900; };
extern struct O *g_EquipMenu;
void EquipMenu_SetParam(void *, struct P *);
void EquipMenu_Start(void){ if (g_EquipMenu) { struct P p; struct O *o = g_EquipMenu; p.a[0] = o->f900.a[0]; p.a[1] = o->f900.a[1]; p.a[2] = o->f900.a[2]; p.a[3] = o->f900.a[3]; p.a[4] = o->f900.a[4]; p.a[5] = o->f900.a[5]; p.b = o->f900.b; p.c = o->f900.c; p.b = 1; p.a[0] = 0; p.a[1] = 0; EquipMenu_SetParam(o->f8EC, &p); } }
