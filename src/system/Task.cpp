#include "game/addr.h"
#include "game/dispatch.h"
#include "game/list_node.h"
#include "game/mem_funcs.h"
#include "game/screen_state.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/task_internal.h"
#include "game/task_list_funcs.h"

extern "C" {
extern int g_TaskDtorDepth;
}

typedef TNode<REF(Task)> Node;

typedef List<REF(Task)>::iterator Iter;

struct HeapTag {
    HeapTag() {}
};

static inline Node *NewNode(const HeapTag &tag = HeapTag())
{
    Node *node = (Node *)Mem_New(sizeof(Node));
    node->next = node;
    node->prev = node;
    return node;
}

static inline void Clear(List<REF(Task)> *list, const HeapTag &tag = HeapTag())
{
    list->head = 0;
    list->head = NewNode();
}

Task *Task_Ctor(Task *task, int owner)
{
    task->vt = Task_vtable;
    Clear(&task->children);
    Iter &first = task->iter1;
    Iter &last = task->iter2;
    task->magic = 0x1234567;
    first = task->children.end();
    last = task->children.end();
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

void Task_RunAll(void *task, int slot)
{
    int i;
    for (i = 0; i < 8; i++)
        Task_RunPriority((Task *)task, slot, i);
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

void Task_Dtor(Task *task, int flags)
{
    if (task) {
        task->vt = &Task_vtable;
        g_TaskDtorDepth++;
        Task_DeleteChildren(task);
        if (task->parent) {
            List<REF(Task)>::iterator iter;
            iter = task->parent->children.begin();
            while (iter != task->parent->children.end()) {
                if (*iter == task) {
                    task->parent->children.erase(iter);
                    break;
                }
                ++iter;
            }
        }
        g_TaskDtorDepth--;
        task->magic = 0;
        if (&task->children) {
            TaskList_Clear((ListHead *)&task->children);
            if (task->children.head)
                Mem_Free(task->children.head);
        }
        if (flags & 1)
            Mem_Free(task);
    }
}

void Task_SetEnabled(Task *task, unsigned char enabled)
{
    int i;
    for (i = 0; i < 2; i++)
        task->slots[i].active = enabled;
}

unsigned char Task_IsEnabled(Task *task)
{
    unsigned char result = 0;
    int i;
    for (i = 0; i < 2; i++)
        result = result || task->slots[i].active;
    return result;
}

struct Obj {
    char p[0x44];
    VTABLE
    VIRTUAL(1, void, v0, (int flags), (void *, int), (self, flags));
};

void Task_DeleteChildren(Task *task)
{
    int i;
    while (task->children.size()) {
        List<REF(Task)>::iterator it = task->children.end();
        --it;
        if (*it)
            ((Obj *)*it)->v0(3);
    }
    for (i = 0; i < 8; i++)
        task->flags[i].used = 0;
}

Addr Task_GetChild(Task *task, int index)
{
    List<REF(Task)>::iterator iter = task->children.begin();
    for (int i = 0; i < index; i++)
        ++iter;
    return (Addr)*iter;
}

void TaskList_Clear(ListHead *listHead)
{
    struct ListNode *node = listHead->head->next;
    while (node != listHead->head) {
        struct ListNode *dead = node;
        node = node->next;
        if (dead)
            Mem_Free(dead);
    }
    struct ListNode *head = listHead->head;
    head->next = head;
    head->prev = head;
}

void Task_SetPriority(Task *task, int priority)
{
    for (int i = 0; i < 2; i++)
        task->slots[i].priority = priority;
    for (int rank = 0; rank < 8; rank++) {
        bool used = task->flags[rank].used | (rank == priority);
        Task_UpdatePriorityMask(task, priority, used);
    }
}

void Task_AddChild(Task *task, Task *child)
{
    int i, j;
    task->children.push_back(child);
    task->iter1 = task->children.end();
    task->iter2 = task->children.end();
    child->parent = task;
    for (i = 0; i < 2; i++) {
        child->slots[i].priority = task->slots[i].priority;
        for (j = 0; j < 8; j++) {
            task->flags[j].used = task->flags[j].used | (j == child->slots[i].priority);
            Task_UpdatePriorityMask(task, j, task->flags[j].used);
        }
    }
}

void Task_SendEvent(Task *task, int event)
{
    ((TaskObject *)task)->OnEvent(event);
    if (task->children.size()) {
        List<REF(Task)>::iterator &cur = task->iter2;
        cur = task->children.begin();
        while (cur != task->children.end()) {
            List<REF(Task)>::iterator start = cur;
            ((TaskObject *)*cur)->SendEvent(event);
            if (!task->children.size())
                break;
            if (cur == task->children.end())
                break;
            if (cur == start)
                ++cur;
        }
        cur = task->children.end();
    }
}

static inline bool IsEnabled(Task *task, int slot, int priority)
{
    TaskFlag *flags = &task->flags[0];
    TaskSlot *slots = &task->slots[0];
    return flags[priority].enabled && slots[slot].enabled;
}

void Task_RunPriority(Task *task, int slot, int priority)
{
    if (task->flags[priority].enabled && task->slots[slot].enabled) {
        if (task->slots[slot].active && task->slots[slot].priority == priority) {
            switch (slot) {
            case TASK_UPDATE:
                if (!task->done)
                    ((TaskObject *)task)->Update();
                task->updated = 1;
                break;
            case TASK_DRAW:
                if (task->updated && !task->done)
                    ((TaskObject *)task)->Draw();
                break;
            }
        }
        if (task->children.size()) {
            List<REF(Task)>::iterator &cur = task->iter1;
            cur = task->children.begin();
            while (cur != task->children.end()) {
                List<REF(Task)>::iterator start = cur;
                Task *child = *cur;
                if (IsEnabled(child, slot, priority))
                    Task_RunPriority(child, slot, priority);
                if (!task->children.size())
                    break;
                if (cur == task->children.end())
                    break;
                if (cur == start)
                    ++cur;
                if (child->done)
                    delete (TaskObject *)child;
            }
            cur = task->children.end();
        }
    }
}

static inline void SetUsed(Task *task, int id, bool on)
{
    task->flags[id].used = on;
}

void Task_UpdatePriorityMask(Task *task, int id, bool on)
{
    if (task->parent) {
        if (!on) {
            for (int i = 0; i < 2; i++) {
                on |= task->slots[i].priority == id;
                if (on)
                    break;
            }
            for (int i = 0; i < 8; i++) {
                on |= task->flags[i].used;
                if (on)
                    break;
            }
        }
        SetUsed(task->parent, id, on);
        Task_UpdatePriorityMask(task->parent, id, on);
    }
}
