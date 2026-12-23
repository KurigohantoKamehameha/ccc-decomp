struct TE { int a, b, c; unsigned char d; };
struct T2 { char pad[0x2BE0]; struct TE e[17]; char p2[0x2CF4 - 0x2BE0 - 17 * 16]; int n; };
extern "C" void EventRes_AddEntry(struct T2 *s, int a, int b, int c, unsigned char d){ int n = s->n; if (n < 15) { s->e[n].a = a; s->e[n].b = b; s->e[n].c = c; s->e[n].d = d; s->n = n + 1; } }
