typedef struct Node { void *data; struct Node *next; } Node;
typedef struct Grp { Node head; char pad[0x1C10 - 8]; } Grp;
typedef struct Mgr { char pad[0x91C]; Grp g[4]; } Mgr;
extern Mgr g_ActorMgr;
void Chara_ReleaseResources(void *, int);
void ActorMgr_ReleaseActors(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        Node *h = &g_ActorMgr.g[i].head;
        Node *n = h->next;
        while (n != h) {
            Node *nx = n->next;
            Chara_ReleaseResources(n->data, 1);
            n = nx;
        }
    }
}
