struct D { char pad[0xC]; int k; };
struct N { struct D *data; struct N *next; };
struct G { char pad[0x91C]; struct { struct N head; char rest[0x1C10 - 8]; } l[4]; };
extern "C" struct G g_ActorMgr;
extern "C" struct D *Actor_FindByKind(int k)
{
    for (int i = 0; i < 4; i++) {
        struct N *h = &g_ActorMgr.l[i].head;
        for (struct N *n = h->next; n != h; n = n->next) {
            struct D *d = n->data;
            if (d->k == k) return d;
        }
    }
    return 0;
}
