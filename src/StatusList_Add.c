#include "game/funcs.h"
#include "game/protos.h"
typedef struct Node { struct Ent *data; struct Node *next; } Node;
typedef struct Ent { int id; int charaMsg; int count; int flags; int timer; Node node; } Ent;
extern Node g_StatusList;
extern int g_StatusPool;
Ent *FixedPool_Take(int);
Ent *StatusList_Add(int a, int id, int c, int d)
{
    Ent *e = 0; Node *n;
    for (n = g_StatusList.next; n != &g_StatusList; n = n->next) {
        if (!n) break;
        if (n->data->id == id) { e = n->data; break; }
    }
    if (!e) {
        e = FixedPool_Take(g_StatusPool);
        if (e) {
        DList_Init(&e->node);
        e->node.data = e;
        DList_InsertBefore(&g_StatusList, &e->node);
        }
    }
    if (e) { e->id = id; e->flags = d; e->count = c; e->timer = 0; e->charaMsg = a; }
    return e;
}
