struct A { char p[0x1C]; unsigned int f1C; char q[0x1B9C - 0x20]; int f1B9C; };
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
            if ((a->f1C & 0x80000000) && a->f1B9C) a->f1B9C = 1;
        }
    }
}
