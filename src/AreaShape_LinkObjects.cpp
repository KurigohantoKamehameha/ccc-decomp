#include "game/actor.h"

extern "C" {


struct FieldObj {
    char pad00[0xF4];
    int linkId;
};

struct Node {
    void *data;
    Node *next;
};

struct ActorList {
    Node head;
    char pad08[0x1C08];
    Node *Begin() { return head.next; }
    Node *End() { return &head; }
};

struct ActorMgr {
    char pad00[0x910];
    ActorList lists[4];
};

struct FieldNodeList {
    Node head;
    Node *Begin() { return head.next; }
    Node *End() { return &head; }
};

struct FieldList {
    char pad00[0x230];
    FieldNodeList list;
};

struct Target {
    int flags;
    void *shape;
    FieldObj *fieldObj;
    Actor *owner;
};

extern ActorMgr g_ActorMgr;
extern FieldList *g_FieldObjLists[4];
Target *AreaShape_FindById(int);

void AreaShape_LinkObjects(void) {
    Node *it;
    for (int i = 0; i < 4; i++) {
        for (it = g_ActorMgr.lists[i].Begin(); it != g_ActorMgr.lists[i].End(); it = it->next) {
            Actor *a = (Actor *)it->data;
            if (a->linkId != -1) {
                Target *t = AreaShape_FindById(a->linkId);
                if (t) t->owner = a;
            }
        }
    }
    for (int j = 0; j < 4; j++) {
        for (it = g_FieldObjLists[j]->list.Begin(); it != g_FieldObjLists[j]->list.End(); it = it->next) {
            FieldObj *o = (FieldObj *)it->data;
            if (o->linkId != -1) {
                Target *t = AreaShape_FindById(o->linkId);
                if (t) t->fieldObj = o;
            }
        }
    }
}
}
