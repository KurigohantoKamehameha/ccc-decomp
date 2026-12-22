extern "C" {

struct E { unsigned short id; short f2, f4; signed char f6, f7; short p[3]; };
struct O { struct E *e; short f4, f6; short h[33]; unsigned char n4A, n4B; };
struct P { char p[0xD4]; signed char fD4; };
int func_08943914(int, struct E *, int, unsigned char, int);
struct P *func_089439E8(int);
struct R1 { int v; R1(int x) : v(x) {} };
static inline int Get(struct O *o, struct E *e){ int h = -1; if (e->f6 >= 0) h = o->h[e->f6]; return h; }
void func_08954D24(struct O *o, int a){ int i = 0; E *e = o->e; if (e) { while (e->id < 0x4000) { if (e) { int h = Get(o, e); int g = h; int r = func_08943914(a, e, g, i, (unsigned int)(o->f4 & 2) >> 1); if (r >= 0) { o->h[i] = r; o->n4A++; o->n4B++; if (e->f7 && h >= 0) { P *p = func_089439E8(g); if (p) p->fD4 |= 8; } } } e++; i++; } } o->f4 |= 1; }

}
