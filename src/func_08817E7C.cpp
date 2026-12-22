extern "C" {
struct Actor { char p[0x1C]; int flags; char q[0x48]; int f68; char r[0x8C4]; Actor *f930, *f934; };
struct Req { Actor *actor; int value; int mode; char node[0xC]; };
struct N { void *data; N *next; };
struct Mgr { char p[0x910]; struct { N head; char rest[0x1C10 - 8]; } l[4]; };
extern N D_08B64968;
extern Mgr g_ActorMgr;
void DList_Remove(void *);
void Mem_Free(void *);
void func_08817E7C(void)
{
    Actor *t = 0;
    N *n = D_08B64968.next;
    if (n != &D_08B64968) {
        Req *r = (Req *)n->data;
        if (r->mode == 1) {
            Actor *a = r->actor;
            if (a) {
                Actor *p = a->f934;
                if (p)
                    t = p;
                else {
                    p = a->f930;
                    if (p)
                        t = p;
                }
            }
        }
        for (int i = 0; i < 4; i++) {
            N *h = &g_ActorMgr.l[i].head;
            for (n = h->next; n != h; n = n->next) {
                Actor *a = (Actor *)n->data;
                if (r->mode == 0 || (a != r->actor && a != t)) {
                    if (!(a->flags & 0x80))
                        a->f68 = r->value;
                }
            }
        }
        DList_Remove(r->node);
        Mem_Free(r);
    }
}
}
