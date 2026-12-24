#include "game/field_obj_list.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"

extern "C" {
extern FieldObjList *g_FieldObjLists[];

int FieldObj_IsEnabledId(int id)
{
    FieldObjList **area;
    int i;
    for (i = 0, area = g_FieldObjLists; i < 4; ++i, ++area) {
        FieldObjNode *head = &(*area)->head;
        FieldObjNode *node;
        for (node = head->next; node != head; node = node->next) {
            FieldObj *item = node->obj;
            if (id == item->id && !(item->flags & 0x10000))
                return 1;
        }
    }
    return 0;
}
}
