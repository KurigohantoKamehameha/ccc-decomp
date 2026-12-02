/* 0x08821070 — matches SNC 1.2.7503.0 -O2 CPP. */
struct D { char pad[0x930]; int k; };
struct N { struct D *data; struct N *next; };
struct G { char pad[0x91C]; struct { struct N head; char rest[0x1C10 - 8]; } l[4]; };
extern "C" struct G D_08B5D330;
extern "C" struct D *func_08821070(int k){ for (int i = 0; i < 4; i++) { struct N *h = &D_08B5D330.l[i].head; for (struct N *n = h->next; n != h; n = n->next) { struct D *d = n->data; if (d->k == k) return d; } } return 0; }

