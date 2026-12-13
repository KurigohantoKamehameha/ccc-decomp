struct D;
struct N { struct D *data; struct N *next; };
struct G { char pad[0x91C]; struct { struct N head; char rest[0x1C10 - 8]; } l[4]; };
extern "C" struct G g_ActorMgr;
extern "C" struct D *func_08820C68(unsigned int idx)
{
    int k = 0;
    for (int i = 0; i < 4; i++) {
        struct N *h = &g_ActorMgr.l[i].head;
        for (struct N *n = h->next; n != h; n = n->next) {
            struct D *d = n->data;
            if (k == idx) return d;
            k++;
        }
    }
    return 0;
}
