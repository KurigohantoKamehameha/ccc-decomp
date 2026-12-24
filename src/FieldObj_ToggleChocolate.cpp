#include "game/field_obj_list.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
extern char *g_FieldObjLists[1];
extern char D_089BDA28[1];
void Flag_SetObject(int, int);

void FieldObj_ToggleChocolate(int id, int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *head = (FieldObjNode *)(g_FieldObjLists[i] + 0x230);
        FieldObjNode *n;
        for (n = head->next; n != (FieldObjNode *)(g_FieldObjLists[i] + 0x230); n = n->next) {
            FieldObj *o = n->obj;
            if (strcmp(o->name, D_089BDA28) == 0 && id == o->id) {
                if (on) {
                    o->flags |= 0x20;
                    Flag_SetObject(o->id, 1);
                } else {
                    o->flags &= ~0x20;
                    Flag_SetObject(o->id, 0);
                }
            }
        }
    }
}
}
