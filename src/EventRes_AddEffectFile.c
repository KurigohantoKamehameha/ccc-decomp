struct E { void *f0; int f4; int f8; };
struct O { char p[0x25A4]; struct E e[15]; char q[0x2CE0 - 0x25A4 - 15 * 12]; int n; };
void *File_Load(char *, int, int, int, int, void *); void EffectSystem_AddPack(void *, int, void *);
void EventRes_AddEffectFile(struct O *o, char *name, int x){ int i; if (o->n < 15) { for (i = 0; i < 15; i++) { if (o->e[i].f0) continue; o->e[i].f4 = x; o->e[i].f0 = File_Load(name, 0, 0, -1, 0, 0); EffectSystem_AddPack(o->e[i].f0, 1, 0); o->n++; break; } } }
