typedef struct Node { void *data; struct Node *next; } Node;
typedef struct Grp { Node head; char pad[0x1C10 - 8]; } Grp;
typedef struct Mgr { char pad[0x910]; Grp g[4]; } Mgr;
extern Mgr g_ActorMgr;
void func_0880AAF8(void *);
void func_08821D44(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        Node *h = &g_ActorMgr.g[i].head;
        Node *n;
        for (n = h->next; n != h; n = n->next)
            func_0880AAF8(n->data);
    }
}
