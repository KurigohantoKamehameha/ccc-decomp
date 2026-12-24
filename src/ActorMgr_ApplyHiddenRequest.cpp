#include "game/actor.h"

extern "C" {

struct Req { Actor *actor; int value; int mode; char node[0xC]; };
struct N { void *data; N *next; };
struct Mgr { char p[0x910]; struct { N head; char rest[0x1C10 - 8]; } l[4]; };
extern N g_HiddenRequests;
extern Mgr g_ActorMgr;
void DList_Remove(void *);
void Mem_Free(void *);
void ActorMgr_ApplyHiddenRequest(void)
{
    Actor *t = 0;
    N *n = g_HiddenRequests.next;
    if (n != &g_HiddenRequests) {
        Req *r = (Req *)n->data;
        if (r->mode == 1) {
            Actor *a = r->actor;
            if (a) {
                Actor *p = a->partner;
                if (p)
                    t = p;
                else {
                    p = a->leader;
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
                        a->nextHidden = r->value;
                }
            }
        }
        DList_Remove(r->node);
        Mem_Free(r);
    }
}
}
