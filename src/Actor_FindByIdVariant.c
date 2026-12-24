struct A { char p[0x14]; int id; char q[0xA9C - 0x18]; int modelVariant; int variant; };
struct Node { struct A *a; struct Node *next; };
struct L { struct Node head; char p[0x1C10 - 8]; };
struct M { char p[0x91C]; struct L l[4]; };
extern struct M g_ActorMgr;
struct A *Actor_FindByIdVariant(int x, int y, int z)
{
    int i;
    for (i = 0; i < 4; i++) {
        struct Node *h = &g_ActorMgr.l[i].head;
        struct Node *n;
        for (n = h->next; n != h; n = n->next) {
            struct A *a = n->a;
            if (a->id == x && a->modelVariant == y && a->variant == z) return a;
        }
    }
    return 0;
}
