typedef struct Node { void *data; struct Node *next; } Node;
typedef struct Grp { Node head; char pad[0x1C10 - 8]; } Grp;
typedef struct Mgr { char pad[0x910]; Grp g[4]; } Mgr;
extern Mgr g_ActorMgr;
void Actor_ClearInvisible(void *);
void ActorMgr_ClearInvisible(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        Node *h = &g_ActorMgr.g[i].head;
        Node *n;
        for (n = h->next; n != h; n = n->next)
            Actor_ClearInvisible(n->data);
    }
}
