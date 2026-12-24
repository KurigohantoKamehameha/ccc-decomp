#include "game/field_obj_list.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/flag_funcs.h"
#include "game/libc_funcs.h"
#include "game/field_obj_globals.h"

extern "C" {
extern char D_089BDA6C[1];

void FieldObj_ToggleJinakoDoor(int n0, int zz22)
{
    FieldObjNode *head = 0;
    FieldObj *o = 0;
    int i;
    for (i = 0; i < 4; i++) {
        head = (FieldObjNode *)(((char * *)g_FieldObjLists)[i] + 0x230);
        for (head = head->next; head != (FieldObjNode *)(((char * *)g_FieldObjLists)[i] + 0x230); head = head->next) {
            o = head->obj;
            if (strcmp(o->name, D_089BDA6C) == 0 && n0 == o->id) {
                if (zz22) {
                    o->flags |= 0x20;
                    Flag_SetJinakoDoor(n0, 1);
                } else {
                    o->flags &= ~0x20;
                    Flag_SetJinakoDoor(n0, 0);
                }
            }
        }
    }
}
}
