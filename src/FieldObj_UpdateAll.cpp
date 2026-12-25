#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/field_obj_globals.h"
#include "game/field_obj_list.h"
#include "game/field_scene_funcs.h"
#include "game/field_funcs.h"
#include "game/game_flags.h"
#include "game/save.h"
#include "game/libc_funcs.h"

void FieldObj_UpdateAll(void)
{
    for (int i = 0; i < 4; i++) {
        FieldObjNode *head = &g_FieldObjLists[i]->head;
        FieldObjNode *node = head->next;
        while (node != &g_FieldObjLists[i]->head) {
            FieldObj *obj = node->obj;
            node = node->next;
            if (!(obj->flags & 0x8000) && (!(obj->flags & 0x100000) || !g_GameState.pauseMode) && !(obj->flags & 0x10000)) {
                FieldObj_UpdateMove(obj);
                if (!FieldObj_Update(obj))
                    FieldObj_Delete(obj);
            }
        }
    }
}

