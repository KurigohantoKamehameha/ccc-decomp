#include "game/field_obj_list.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/flag_funcs.h"
#include "game/libc_funcs.h"
#include "game/field_obj_globals.h"

extern "C" {
extern char D_089BDA28[1];

void FieldObj_ToggleChocolate(int id, int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *node;
        for (node = head->next; node != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230); node = node->next) {
            FieldObj *fieldObj = node->obj;
            if (strcmp(fieldObj->name, D_089BDA28) == 0 && id == fieldObj->id) {
                if (on) {
                    fieldObj->flags |= 0x20;
                    Flag_SetObject((void *)fieldObj->id, 1);
                } else {
                    fieldObj->flags &= ~0x20;
                    Flag_SetObject((void *)fieldObj->id, 0);
                }
            }
        }
    }
}
}
