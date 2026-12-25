#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/field_obj_globals.h"
#include "game/field_obj_list.h"
#include "game/field_scene_funcs.h"
#include "game/field_funcs.h"
#include "game/game_flags.h"
#include "game/save.h"
#include "game/libc_funcs.h"

void FieldObj_PushDrawFlags(int flags)
{
    for (int i = 0; i < 4; i++) {
        FieldObjNode *head = &g_FieldObjLists[i]->head;
        FieldObjNode *node = head->next;
        while (node != &g_FieldObjLists[i]->head) {
            FieldObj *obj = node->obj;
            obj->savedDrawFlags = obj->drawFlags;
            obj->drawFlags |= flags;
            node = node->next;
        }
    }
}

