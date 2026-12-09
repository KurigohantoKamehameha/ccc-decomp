struct A { char p[0xC]; int fC; };
struct Node { struct A *a; struct Node *next, *prev; };
struct L { struct Node head; char p[0x1C04]; };
struct M { char p[0x910]; struct L l[4]; };
extern struct M g_ActorMgr;
int func_0882171C(struct A *, int);
int func_08821684(void){ struct Node *n; int c = 0; for (n = g_ActorMgr.l[1].head.next; n != &g_ActorMgr.l[1].head; n = n->next) { struct A *a = n->a; if (a->fC == 2) continue; if (a->fC == 3) continue; if (func_0882171C(a, 0)) c++; } return c; }
