#include "game/stl.h"
#include "game/mem_funcs.h"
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

extern "C" Reg *Task_Ctor(Reg *backlog, int owner)
{
    backlog->vt = Task_vtable;
    Clear(&backlog->items);
    Iter &first = backlog->first;
    Iter &last = backlog->last;
    backlog->magic = 0x1234567;
    first = backlog->items.end();
    last = backlog->items.end();
    backlog->parent = 0;
    for (int i = 0; i < 8; i++) {
        backlog->flags[i].enabled = 1;
        backlog->flags[i].used = 0;
    }
    for (int i = 0; i < 2; i++) {
        backlog->slots[i].active = 1;
        backlog->slots[i].enabled = 1;
        backlog->slots[i].priority = 2;
    }
    backlog->done = 0;
    backlog->updated = 0;
    backlog->owner = owner;
    backlog->f3C = 0;
    backlog->f40 = 0;
    return backlog;
}
