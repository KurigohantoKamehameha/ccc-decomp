#include "game/stl.h"
extern "C" char Task_vtable[1];
struct Item;
typedef TNode<Item *> Node;
typedef List<Item *>::iterator Iter;

struct HeapTag {
    HeapTag() {}
};

struct Flag {
    unsigned char enabled, used;
};

struct Slot {
    unsigned char active, enabled;
    int priority;
};

struct Reg {
    int magic;
    List<Item *> items;
    Iter first, last;
    Item *parent;
    Flag flags[8];
    Slot slots[2];
    unsigned char done, updated;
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

extern "C" Reg *Task_Ctor(Reg *r, int owner)
{
    r->vt = Task_vtable;
    Clear(&r->items);
    Iter &first = r->first;
    Iter &last = r->last;
    r->magic = 0x1234567;
    first = r->items.end();
    last = r->items.end();
    r->parent = 0;
    for (int i = 0; i < 8; i++) {
        r->flags[i].enabled = 1;
        r->flags[i].used = 0;
    }
    for (int i = 0; i < 2; i++) {
        r->slots[i].active = 1;
        r->slots[i].enabled = 1;
        r->slots[i].priority = 2;
    }
    r->done = 0;
    r->updated = 0;
    r->owner = owner;
    r->f3C = 0;
    r->f40 = 0;
    return r;
}
