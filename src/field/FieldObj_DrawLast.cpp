#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/field_obj_globals.h"
#include "game/field_obj_list.h"
#include "game/game_flags.h"
#include "game/save.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldObj_DrawLast(void)
{
    int index;
    int drawFlags;
    FieldObjNode *head;
    FieldObj *fieldObj;
    FieldObjNode *node;

    if ((Field_HasFlag(0x1100) == 0) && (g_GameState.flags & GAME_FIELD_ACTIVE)) {
        for (index = 0; index < 4; index++) {
            head = &g_FieldObjLists[index]->head;
            node = head->next;
            if (node != head) {
                do {
                    fieldObj = node->obj;
                    if (!(fieldObj->flags & 0x10000)) {
                        drawFlags = fieldObj->drawFlags;
                        if (!(drawFlags & 1) && (drawFlags & 8)) {
                            FieldObj_Draw(fieldObj);
                        }
                    }
                    node = node->next;
                } while (node != &g_FieldObjLists[index]->head);
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
