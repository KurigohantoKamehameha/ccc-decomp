#include "game/status_list.h"
#include "game/d_list_funcs.h"
#include "game/fixed_pool_funcs.h"
#include "game/status_list_funcs.h"
#include "game/status_list_globals.h"
#include "game/status_menu_globals.h"

extern "C" {

FieldStatus *StatusList_Add(int a, int id, int c, int d)
{
    FieldStatus *e = 0;
    DListNode *n;
    for (n = g_StatusList.next; n != &g_StatusList; n = n->next) {
        if (!n)
            break;
        if (((FieldStatus *)n->data)->kind == id) {
            e = (FieldStatus *)n->data;
            break;
        }
    }
    if (!e) {
        e = (FieldStatus *)FixedPool_Take((void *)g_StatusPool);
        if (e) {
            DList_Init(&e->node);
            e->node.data = e;
            DList_InsertBefore(&g_StatusList, &e->node);
        }
    }
    if (e) {
        e->kind = id;
        e->flags = d;
        e->count = c;
        e->timer = 0;
        e->charaMsg = a;
    }
    return e;
}
}
