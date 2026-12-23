#include "game/mob_layout.h"

union Color { int v; struct { unsigned char r, g, b, a; }; };
struct Part { char p[0x10]; int f10; char q[0x170]; Color c; char r[0x48]; float x, y; char s[8]; };

struct Lay { int f0; MobLayout *mob; };
struct S { char p[0x48]; Lay *lay; char q[0x6C]; int cur; int fBC; char text[7][0x40]; bool off[6]; };
extern "C" { int Mob_FindPart(MobLayout *, const char *); extern const char *D_08A2956C[6]; void Text_DrawFormatted(float, float, float, float, int, int, int, int, int, int, char *, int, unsigned int, int, int, int, int, int, int); }
extern "C" void Choice_Draw(S *s, int i){ if (i >= 0 && (unsigned int)i < 6) { int n = Mob_FindPart(s->lay->mob, D_08A2956C[i]); if (n >= 0) { Part *p = &((Part *)s->lay->mob->parts)[n]; float x = p->x, y = p->y; int c = p->c.v; if (((unsigned char *)s + i)[0x280]) c = (p->c.a << 24) | ((p->c.g >> 1) << 16) | ((p->c.g >> 1) << 8) | (p->c.r >> 1); if (s->cur == i) c = (p->c.a << 24) | 0x48300D;
 Text_DrawFormatted(x, y + 8.0f, 1.0f, 1.0f, 15, -1, 4, 2, -1, 99, s->text[i], 0, c, 0, 0x200000, 0, p->f10, 0, 0); } } }
