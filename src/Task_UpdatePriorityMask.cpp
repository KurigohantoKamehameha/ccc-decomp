#include "game/task_funcs.h"

extern "C" {
typedef struct Pair {
    unsigned char a, b;
} Pair;

typedef struct Ref {
    int id;
    int f4;
} Ref;

typedef struct Task {
    char pad00[0x10];
    struct Task *parent;
    Pair pairs[10];
    Ref refs[2];
} Task;

void Task_UpdatePriorityMask(Task *task, int id, bool on)
{
    if (task->parent) {
        if (!on) {
            for (int i = 0; i < 2; i++) {
                on |= task->refs[i].id == id;
                if (on)
                    break;
            }
            for (int i = 0; i < 8; i++) {
                on |= task->pairs[i].b;
                if (on)
                    break;
            }
        }
        task->parent->pairs[id].b = on & 0xFF;
        Task_UpdatePriorityMask(task->parent, id, on);
    }
}
}
