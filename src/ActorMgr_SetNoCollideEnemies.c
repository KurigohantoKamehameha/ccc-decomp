struct A { char p[0x14]; int id; char q[0x40 - 0x18]; int stateFlags; char r[0x990 - 0x44]; signed char name; };
struct Node { struct A *a; struct Node *next; };
struct L { struct Node head; char p[0x1C10 - 8]; };
struct M { char p[0x910]; struct L l[4]; };
extern struct M g_ActorMgr;
void ActorMgr_SetNoCollideEnemies(int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        struct Node *h = &g_ActorMgr.l[i].head;
        struct Node *n;
        for (n = h->next; n != h; n = n->next) {
            struct A *a = n->a;
            if (a->id >= 0x39 && a->id < 0x98 && !a->name) {
                if (on) a->stateFlags |= 0x4000;
                else a->stateFlags &= ~0x4000;
            }
        }
    }
}
