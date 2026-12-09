struct Node { void *data; struct Node *next; };
struct L { struct Node head; char p[0x1C10 - 8]; };
struct M { char p[0x910]; struct L l[4]; };
extern struct M g_ActorMgr;
void func_0881FB88(void *); void func_0881FBA4(void *);
void func_0881F828(int on){ int i; for (i = 0; i < 4; i++) { struct Node *h = &g_ActorMgr.l[i].head; struct Node *n; for (n = h->next; n != h; n = n->next) { if (on) func_0881FB88(n->data); else func_0881FBA4(n->data); } } }
