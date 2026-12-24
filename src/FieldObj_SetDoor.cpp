#include "game/field_obj_list.h"
#include "game/field_obj.h"
#include "game/actor_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/flag_funcs.h"
#include "game/libc_funcs.h"
#include "game/field_obj_globals.h"

extern "C" {
extern char D_089BD998[1];
extern char D_089BD9A0[1];
extern char D_089BD9B0[1];
extern char D_089BD9C0[1];
extern char D_089BD9D0[1];
extern char D_089BD9E0[1];
extern char D_089BD9E8[1];
extern char D_089BD9F8[1];
extern char D_089BDA08[1];
extern char D_089BDA18[1];

void FieldObj_SetDoor(int id, int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        FieldObjNode *n;
        for (n = ((FieldObjNode *)(((char * *)g_FieldObjLists)[i] + 0x230))->next;
            n != (FieldObjNode *)(((char * *)g_FieldObjLists)[i] + 0x230); n = n->next) {
            FieldObj *o = n->obj;
            if ((strcmp(o->name, D_089BD998) == 0 || strcmp(o->name, D_089BD9A0) == 0 ||
                    strcmp(o->name, D_089BD9B0) == 0 || strcmp(o->name, D_089BD9C0) == 0 ||
                    strcmp(o->name, D_089BD9D0) == 0) &&
                id == o->id) {
                if (on) {
                    Actor *a = Actor_FindByKind(1);
                    if (a)
                        a->aiEvents |= 0x2000;
                    o->flags |= 0x20;
                    Flag_SetDoor(o->id, 1);
                } else {
                    o->flags &= ~0x20;
                    Flag_SetDoor(o->id, 0);
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        FieldObjNode *n;
        for (n = ((FieldObjNode *)(((char * *)g_FieldObjLists)[i] + 0x230))->next;
            n != (FieldObjNode *)(((char * *)g_FieldObjLists)[i] + 0x230); n = n->next) {
            FieldObj *o = n->obj;
            if ((strcmp(o->name, D_089BD9E0) == 0 || strcmp(o->name, D_089BD9E8) == 0 ||
                    strcmp(o->name, D_089BD9F8) == 0 || strcmp(o->name, D_089BDA08) == 0 ||
                    strcmp(o->name, D_089BDA18) == 0) &&
                id == o->id) {
                if (on)
                    o->flags |= 0x20;
                else
                    o->flags &= ~0x20;
            }
        }
    }
}
}
