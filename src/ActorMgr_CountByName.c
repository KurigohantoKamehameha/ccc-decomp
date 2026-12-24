struct A { char p[0x990]; char name[16]; };
struct Node { struct A *a; struct Node *next; };
struct L { struct Node head; char p[0x1C10 - 8]; };
struct M { char p[0x910]; struct L l[4]; };
extern struct M g_ActorMgr;
int strcmp(const char *, const char *);
int ActorMgr_CountByName(const char *name)
{
    int n = 0;
    int i;
    for (i = 0; i < 4; i++) {
        struct Node *h = &g_ActorMgr.l[i].head;
        struct Node *p;
        for (p = h->next; p != h; p = p->next) {
            if (strcmp(p->a->name, name) == 0) n++;
        }
    }
    return n;
}
