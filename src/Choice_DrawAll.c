struct H { int a; int f4; };
struct O { char p[0x48]; struct H *f48; char f4C[4]; char f50[0xBC - 0x50]; int fBC; };
void func_088E4AC0(int, float, float, void *); void Choice_Draw(struct O *, int); void MenuIndicator_Draw(void *);
void Choice_DrawAll(struct O *o){ int i; func_088E4AC0(o->f48->f4, 0.0f, 0.0f, 0); for (i = 0; i < o->fBC; i++) Choice_Draw(o, i); MenuIndicator_Draw(o->f50); }
