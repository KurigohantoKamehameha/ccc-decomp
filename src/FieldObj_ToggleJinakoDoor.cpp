#include "game/field_obj_list.h"
#include "game/field_obj.h"

extern "C" {
extern char *g_FieldObjLists[1];
extern char D_089BDA6C[1];
int strcmp(const char *, const char *);
void Flag_SetJinakoDoor(int, unsigned char);

void FieldObj_ToggleJinakoDoor(int n0, int zz22)
{
    FieldObjNode *head = 0;
    FieldObj *o = 0;
    int i;
    for (i = 0; i < 4; i++) {
        head = (FieldObjNode *)(g_FieldObjLists[i] + 0x230);
        for (head = head->next; head != (FieldObjNode *)(g_FieldObjLists[i] + 0x230); head = head->next) {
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
