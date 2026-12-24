#include "game/field_obj_list.h"
#include "game/field_obj.h"

extern "C" {
extern char *g_FieldObjLists[1];
extern char D_089BDA60[1];
int strcmp(const char *, const char *);
int Flag_SetFloorObject(int, unsigned char);

void FieldObj_ToggleRaniDoor(int id, int on)
{
    FieldObjNode *n = 0;
    FieldObj *o = 0;
    int i;
    for (i = 0; i < 4; i++) {
        n = (FieldObjNode *)(g_FieldObjLists[i] + 0x230);
        for (n = n->next; n != (FieldObjNode *)(g_FieldObjLists[i] + 0x230); n = n->next) {
            o = n->obj;
            if (strcmp(o->name, D_089BDA60) == 0 && id == o->id) {
                if (on) {
                    o->flags |= 0x20;
                    Flag_SetFloorObject(id, 1);
                } else {
                    o->flags &= ~0x20;
                    Flag_SetFloorObject(id, 0);
                }
            }
        }
    }
}
}
