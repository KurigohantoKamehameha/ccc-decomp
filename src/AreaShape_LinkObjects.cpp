#include "game/dlist.h"
#include "game/actor.h"
#include "game/area_shape.h"
#include "game/field_obj.h"
#include "game/area_shape_funcs.h"
#include "game/field_obj_globals.h"

extern "C" {
struct ActorList {
    DListNode head;
    char pad0C[0x1C04];

    DListNode *Begin() { return head.next; }

    DListNode *End() { return &head; }
};

struct ActorMgr {
    char pad00[0x910];
    ActorList lists[4];
};

struct FieldNodeList {
    DListNode head;

    DListNode *Begin() { return head.next; }

    DListNode *End() { return &head; }
};

struct FieldList {
    char pad00[0x230];
    FieldNodeList list;
};

extern ActorMgr g_ActorMgr;

void AreaShape_LinkObjects(void)
{
    DListNode *it;
    for (int i = 0; i < 4; i++) {
        for (it = g_ActorMgr.lists[i].Begin(); it != g_ActorMgr.lists[i].End(); it = it->next) {
            Actor *a = (Actor *)it->data;
            if (a->linkId != -1) {
                AreaShape *t = (AreaShape *)AreaShape_FindById(a->linkId);
                if (t)
                    t->owner = a;
            }
        }
    }
    for (int j = 0; j < 4; j++) {
        for (it = ((FieldList * *)g_FieldObjLists)[j]->list.Begin(); it != ((FieldList * *)g_FieldObjLists)[j]->list.End(); it = it->next) {
            FieldObj *o = (FieldObj *)it->data;
            if (o->markerId != -1) {
                AreaShape *t = (AreaShape *)AreaShape_FindById(o->markerId);
                if (t)
                    t->fieldObj = o;
            }
        }
    }
}
}
