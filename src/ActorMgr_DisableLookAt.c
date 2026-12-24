struct Node { void *data; struct Node *next; };
struct L { struct Node head; char p[0x1C10 - 8]; };
struct M { char p[0x910]; struct L l[4]; };
extern struct M g_ActorMgr;
void Actor_DisableLookAt(void *); void Actor_EnableLookAt(void *);
void ActorMgr_DisableLookAt(int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        struct Node *h = &g_ActorMgr.l[i].head;
        struct Node *n;
        for (n = h->next; n != h; n = n->next) {
            if (on) Actor_DisableLookAt(n->data);
            else Actor_EnableLookAt(n->data);
        }
    }
}
