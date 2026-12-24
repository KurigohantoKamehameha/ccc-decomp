#include "game/task_funcs.h"

extern "C" {
typedef struct Pair {
    unsigned char a, b;
} Pair;

typedef struct Ref {
    int id;
    int f4;
} Ref;

typedef struct Node {
    char pad00[0x10];
    struct Node *parent;
    Pair pairs[10];
    Ref refs[2];
} Node;

void Task_UpdatePriorityMask(Node *n, int id, bool on)
{
    if (n->parent) {
        if (!on) {
            for (int i = 0; i < 2; i++) {
                on |= n->refs[i].id == id;
                if (on)
                    break;
            }
            for (int i = 0; i < 8; i++) {
                on |= n->pairs[i].b;
                if (on)
                    break;
            }
        }
        n->parent->pairs[id].b = on & 0xFF;
        Task_UpdatePriorityMask(n->parent, id, on);
    }
}
}
