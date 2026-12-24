struct A { char p[0x1C]; unsigned int flags; char q[0x1B9C - 0x20]; int timer; };
struct Node { struct A *a; struct Node *next; };
struct L { struct Node head; char p[0x1C10 - 8]; };
struct M { char p[0x910]; struct L l[4]; };
extern struct M g_ActorMgr;
void ActorMgr_ExpireTimers(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        struct Node *h = &g_ActorMgr.l[i].head;
        struct Node *n;
        for (n = h->next; n != h; n = n->next) {
            struct A *a = n->a;
            if ((a->flags & 0x80000000) && a->timer) a->timer = 1;
        }
    }
}
