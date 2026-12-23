#include "game/stl.h"
extern "C" char D_08A2D068[1];
struct Item;
typedef TNode<Item *> Node;
typedef List<Item *>::iterator Iter;
struct HeapTag { HeapTag() {} };
struct Flag { unsigned char used, busy; };
struct Slot { unsigned char used, busy; int id; };
struct Reg {
    int magic;
    List<Item *> items;
    Iter first, last;
    Item *cur;
    Flag flags[8];
    Slot slots[2];
    unsigned char f34, f35;
    int owner, f3C, f40;
    void *vt;
};
static inline Node *NewNode(const HeapTag &tag = HeapTag())
{
    Node *n = (Node *)Mem_New(sizeof(Node));
    n->next = n;
    n->prev = n;
    return n;
}
static inline void Clear(List<Item *> *l, const HeapTag &tag = HeapTag())
{
    l->head = 0;
    l->head = NewNode();
}
extern "C" Reg *List_Init(Reg *r, int owner)
{
    r->vt = D_08A2D068;
    Clear(&r->items);
    Iter &first = r->first;
    Iter &last = r->last;
    r->magic = 0x1234567;
    first = r->items.end();
    last = r->items.end();
    r->cur = 0;
    for (int i = 0; i < 8; i++) {
        r->flags[i].used = 1;
        r->flags[i].busy = 0;
    }
    for (int i = 0; i < 2; i++) {
        r->slots[i].used = 1;
        r->slots[i].busy = 1;
        r->slots[i].id = 2;
    }
    r->f34 = 0;
    r->f35 = 0;
    r->owner = owner;
    r->f3C = 0;
    r->f40 = 0;
    return r;
}
