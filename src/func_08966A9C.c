typedef struct Node { struct Ent *data; struct Node *next; } Node;
typedef struct Ent { int id; int a; int c; int d; int e; Node node; } Ent;
extern Node D_08B6CE40;
extern int D_08A2B618;
Ent *func_088E4118(int);
void DList_Init(Node *);
void DList_InsertAfter(Node *, Node *);
Ent *func_08966A9C(int a, int id, int c, int d)
{
    Ent *e = 0; Node *n;
    for (n = D_08B6CE40.next; n != &D_08B6CE40; n = n->next) {
        if (!n) break;
        if (n->data->id == id) { e = n->data; break; }
    }
    if (!e) {
        e = func_088E4118(D_08A2B618);
        if (e) {
        DList_Init(&e->node);
        e->node.data = e;
        DList_InsertAfter(&D_08B6CE40, &e->node);
        }
    }
    if (e) { e->id = id; e->d = d; e->c = c; e->e = 0; e->a = a; }
    return e;
}
