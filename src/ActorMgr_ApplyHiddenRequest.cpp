#include "game/actor.h"

extern "C" {

struct Req { Actor *actor; int value; int mode; char node[0xC]; };
extern ActorLink g_HiddenRequests;
extern Actor g_ActorMgr[4];
void DList_Remove(void *);
void Mem_Free(void *);
void ActorMgr_ApplyHiddenRequest(void)
{
    Actor *t = 0;
    ActorLink *n = g_HiddenRequests.next;
    if (n != &g_HiddenRequests) {
        Req *r = (Req *)n->actor;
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
            ActorLink *h = &g_ActorMgr[i].node;
            for (n = h->next; n != h; n = n->next) {
                Actor *a = n->actor;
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
