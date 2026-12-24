#include "game/field_obj_list.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/flag_funcs.h"
#include "game/libc_funcs.h"
#include "game/field_obj_globals.h"

extern "C" {
extern char D_089BDA40[1];

void FieldObj_ToggleShieldLv2(int id, int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(((char * *)g_FieldObjLists)[i] + 0x230);
        FieldObjNode *n;
        for (n = head->next; n != (FieldObjNode *)(((char * *)g_FieldObjLists)[i] + 0x230); n = n->next) {
            FieldObj *o = n->obj;
            if (strcmp(o->name, D_089BDA40) == 0 && id == o->id) {
                if (on) {
                    o->flags |= 0x20;
                    Flag_SetShieldLv2(o->id, 1);
                } else {
                    o->flags &= ~0x20;
                    Flag_SetShieldLv2(o->id, 0);
                }
            }
        }
    }
}
}
