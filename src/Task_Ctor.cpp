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

struct Task {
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

extern "C" Task *Task_Ctor(Task *task, int owner)
{
    task->vt = Task_vtable;
    Clear(&task->items);
    Iter &first = task->first;
    Iter &last = task->last;
    task->magic = 0x1234567;
    first = task->items.end();
    last = task->items.end();
    task->parent = 0;
    for (int i = 0; i < 8; i++) {
        task->flags[i].enabled = 1;
        task->flags[i].used = 0;
    }
    for (int i = 0; i < 2; i++) {
        task->slots[i].active = 1;
        task->slots[i].enabled = 1;
        task->slots[i].priority = 2;
    }
    task->done = 0;
    task->updated = 0;
    task->owner = owner;
    task->f3C = 0;
    task->f40 = 0;
    return task;
}
