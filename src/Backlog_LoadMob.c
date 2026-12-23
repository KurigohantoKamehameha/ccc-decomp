struct F { int f0; int f4; };
struct L { char p[0x88]; char *f88; };
struct X { char p[0x1C]; int *f1C; };
struct O { char p[0x48]; struct X *f48; };
struct L *LayoutRes_Get(int, int); void Mob_SetPriority(struct L *, int); struct X *Mob_CreateOrFail(int, struct L *, int, int, void *);
void Backlog_LoadMob(struct O *o){ struct L *l = LayoutRes_Get(0x25, 1); struct X *x; struct F *f; Mob_SetPriority(l, 0xD); x = Mob_CreateOrFail(1, l, -1, 0, 0); o->f48 = x; *x->f1C = 0x10; f = (struct F *)(l->f88 + 0x5A0); f->f0 |= 0x400; f->f4 = -1; }
