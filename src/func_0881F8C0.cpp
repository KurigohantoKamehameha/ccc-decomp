/* 0x0881F8C0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct N { void *data; struct N *next; };
struct G { char pad[0x910]; struct { struct N head; char rest[0x1C10 - 8]; } l[4]; };
extern "C" struct G D_08B5D330;
extern "C" void func_0881F9F8(void *);
extern "C" void func_0881F8C0(void){ for (int i = 0; i < 4; i++) { struct N *h = &D_08B5D330.l[i].head; for (struct N *n = h->next; n != h; n = n->next) if (n->data) func_0881F9F8(n->data); } }

