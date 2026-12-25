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

typedef TNode<Task *> Node;

typedef List<Task *>::iterator Iter;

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

static inline void Clear(List<Task *> *list, const HeapTag &tag = HeapTag())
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

void Task_Dtor(Task *task, int flags)
{
    if (task) {
        task->vt = &Task_vtable;
        g_TaskDtorDepth++;
        Task_DeleteChildren(task);
        if (task->parent) {
            List<Task *>::iterator iter;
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
    virtual void v0(int);
};

void Task_DeleteChildren(Task *task)
{
    int i;
    while (task->children.size()) {
        List<Task *>::iterator it = task->children.end();
        --it;
        if (*it)
            ((Obj *)*it)->v0(3);
    }
    for (i = 0; i < 8; i++)
        task->flags[i].used = 0;
}

int Task_GetChild(Task *task, int index)
{
    List<Task *>::iterator iter = task->children.begin();
    for (int i = 0; i < index; i++)
        ++iter;
    return (int)*iter;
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
