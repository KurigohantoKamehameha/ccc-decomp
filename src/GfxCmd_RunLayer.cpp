#include "game/gfx_cmd_funcs.h"

extern "C" {
typedef struct Node {
    int type;
    struct Node *next;
} Node;

typedef struct Slot {
    int pad;
    Node *head;
} Slot;

typedef struct Bank {
    Slot *slots;
    int pad;
} Bank;

extern Bank *g_GfxLists;
extern Bank *g_GfxBackLists;
extern int g_GfxPriorityCount;
extern void (*g_GfxCmdHandlers[])(Node *);

void GfxCmd_RunLayer(int idx, int alt)
{
    Bank *b;
    Node *n;
    int i;
    b = alt ? g_GfxBackLists : g_GfxLists;
    for (i = 0; i < g_GfxPriorityCount; i++) {
        for (n = b[idx].slots[i].head; n; n = n->next) {
            g_GfxCmdHandlers[n->type](n);
        }
    }
}
}
