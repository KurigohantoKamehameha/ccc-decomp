#include "game/field_obj_list.h"

typedef struct Item { char pad[0xE8]; int id; unsigned flags; } Item;


extern FieldObjList *g_FieldObjLists[];
int FieldObj_IsEnabledId(int id)
{
    FieldObjList **area;
    int i;
    for (i = 0, area = g_FieldObjLists; i < 4; ++i, ++area) {
        FieldObjNode *head = &(*area)->head;
        FieldObjNode *node;
        for (node = head->next; node != head; node = node->next) {
            Item *item = node->obj;
            if (id == item->id && !(item->flags & 0x10000)) return 1;
        }
    }
    return 0;
}
