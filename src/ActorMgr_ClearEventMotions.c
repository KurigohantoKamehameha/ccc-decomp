struct A { char p[0x20]; int assetFlags; char q[0x470 - 0x24]; int f470; int f474; };
struct Node { struct A *a; struct Node *next; };
struct L { struct Node head; char p[0x1C10 - 8]; };
struct M { char p[0x91C]; struct L l[4]; };
extern struct M g_ActorMgr;
void ActorMgr_ClearEventMotions(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        struct Node *h = &g_ActorMgr.l[i].head;
        struct Node *n;
        for (n = h->next; n != h; n = n->next) {
            struct A *a = n->a;
            if (a) {
                if (!(a->assetFlags & 8)) {
                    a->f470 = 0;
                    a->f474 = 0;
                } else a->assetFlags &= ~8;
            }
        }
    }
}
