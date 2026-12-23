#include "game/save.h"
struct O { int f0; char p[0x1C0 - 4]; void *f1C0; };
extern char D_089BD800[1], D_089BD814[1];
void *memset(void *, int, unsigned int); int sprintf(char *, const char *, ...); void Event_RequestPak(void *, char *, int, int, int);
void Event_RequestPlayerPak(struct O *o, int k){ if (k == 2) { int id = -1; char buf[128]; Save *s; int n; memset(buf, 0, 0x80); s = &g_Save; n = s->fC; if (s->f8 == 0) { sprintf(buf, D_089BD800, n, k); id = n + 0x65; } else { int one = 1; if (s->f8 == one) { sprintf(buf, D_089BD814, n, k); id = n + 0x69; } } Event_RequestPak(o->f1C0, buf, id, 1, 0); o->f0 = 2; } }
