#include "game/layout.h"

struct L { char d[0x50]; };
struct Row { struct L a, b, c, d; };
struct Pair { struct L a, b; };
struct O { char p[0x50]; Layout f50; struct Row rows[6]; char q[0x830 - 0x830]; struct Pair pairs[2]; char r[0x970 - 0x970]; char f970[0x80]; char f9F0[4]; };
void func_08888E24(void); void Layout_Draw(Layout *); void MenuIndicator_Draw(void *); void func_0889CC08(void *); void func_08888450(struct O *); void Surface_Draw(struct L *);
void func_08887584(struct O *o){ int i; func_08888E24(); Layout_Draw(&o->f50); MenuIndicator_Draw(o->f970); func_0889CC08(o->f9F0); func_08888450(o); { int j; for (j = 0; j < 6; j++) { Surface_Draw(&o->rows[j].a); Surface_Draw(&o->rows[j].d); Surface_Draw(&o->rows[j].b); Surface_Draw(&o->rows[j].c); } } for (i = 0; i < 2; i++) { Surface_Draw(&o->pairs[i].a); Surface_Draw(&o->pairs[i].b); } }
