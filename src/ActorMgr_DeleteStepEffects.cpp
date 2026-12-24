struct N { void *data; struct N *next; };
struct G { char pad[0x910]; struct { struct N head; char rest[0x1C10 - 8]; } l[4]; };
extern "C" struct G g_ActorMgr;
extern "C" void Actor_DeleteStepEffects(void *);
extern "C" void ActorMgr_DeleteStepEffects(void)
{
    for (int i = 0; i < 4; i++) {
        struct N *h = &g_ActorMgr.l[i].head;
        for (struct N *n = h->next; n != h; n = n->next) if (n->data) Actor_DeleteStepEffects(n->data);
    }
}
