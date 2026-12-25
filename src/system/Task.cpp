#include "game/mem_funcs.h"
#include "game/screen_state.h"
#include "game/stl.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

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
    Node *node = (Node *)Mem_New(sizeof(Node));
    node->next = node;
    node->prev = node;
    return node;
}

static inline void Clear(List<Item *> *list, const HeapTag &tag = HeapTag())
{
    list->head = 0;
    list->head = NewNode();
}

Task *Task_Ctor(Task *task, int owner)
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

void Task_RunAll(void *task, void *slot)
{
    int i;
    for (i = 0; i < 8; i++)
        Task_RunPriority((Task *)task, (int)slot, i);
}

int Task_ReturnFalse(void)
{
    return 0;
}

void Task_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
{
    bool same = state->current == *method;
    bool changed = !same;
    if (force)
        changed = true;
    if (changed) {
        state->previous = state->current;
        state->current = *method;
        state->phase = 0;
    }
}

void Task_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    Task_SetStateRef(state, &copy, force);
}

void Task_SetPhase(ScreenState *screenState, int phase)
{
    screenState->phase = phase;
}

void Task_UpdateDefault(void)
{
}

void Task_DrawDefault(void)
{
}
