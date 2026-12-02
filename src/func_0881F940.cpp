struct N { void *data; struct N *next; };
struct G { char pad[0x910]; struct { struct N head; char rest[0x1C10 - 8]; } l[4]; };
extern "C" struct G g_ActorMgr;
extern "C" void func_0881FCA0(void *);
extern "C" void func_0881F940(void){ for (int i = 0; i < 4; i++) { struct N *h = &g_ActorMgr.l[i].head; for (struct N *n = h->next; n != h; n = n->next) if (n->data) func_0881FCA0(n->data); } }
