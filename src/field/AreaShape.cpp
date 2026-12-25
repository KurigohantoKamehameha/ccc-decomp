#include "game/area_shape.h"
#include "game/actor.h"
#include "game/area_shape_funcs.h"
#include "game/area_shape_globals.h"
#include "game/d_list_funcs.h"
#include "game/dlist.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/field_obj_globals.h"
#include "game/field_obj_list.h"
#include "game/mem_funcs.h"

void AreaShape_InitList(void)
{
    DList_Init((DListNode *)((char *)&g_AreaShapeList));
}

AreaShape *AreaShape_New(void *shape)
{
    AreaShape *r = (AreaShape *)Mem_New(sizeof(AreaShape));
    DList_Init(&r->node);
    r->node.data = r;
    r->flags = 0;
    r->shape = shape;
    r->fieldObj = 0;
    r->owner = 0;
    return r;
}

void AreaShape_Add(DesignMarker *designMarker)
{
    int r0 = (int)AreaShape_New(designMarker);
    DList_InsertBefore((DListNode *)(&g_AreaShapeList), (DListNode *)(r0 + 16));
}

void AreaShape_DeleteAll(void)
{
    void *temp_s1;
    void *var_a0;

    var_a0 = (*(void **)((char *)(&g_AreaShapeList) + 4));
    if (var_a0 != &g_AreaShapeList) {
        do {
            temp_s1 = (*(void **)((char *)var_a0 + 4));
            AreaShape_Delete((AreaShape *)(*(int *)((char *)var_a0 + 0)));
            var_a0 = temp_s1;
        } while (var_a0 != &g_AreaShapeList);
    }
}

void AreaShape_Delete(AreaShape *areaShape)
{
    int p0 = (int)areaShape;
    DList_Remove((DListNode *)(p0 + 16));
    Mem_Free((void *)p0);
}

#define NULL 0

void *AreaShape_FindById(int arg0)
{
    void *temp_v0;
    void *var_a1;

    var_a1 = (*(void **)((char *)(&g_AreaShapeList) + 4));
    if (var_a1 != &g_AreaShapeList) {
    loop_1:
        temp_v0 = (*(void **)((char *)var_a1 + 0));
        if ((short)((*(int *)((char *)((*(void **)((char *)temp_v0 + 4))) + 0x28)) & 0xFFFF) != arg0) {
            var_a1 = (*(void **)((char *)var_a1 + 4));
            if (var_a1 == &g_AreaShapeList) {
                return NULL;
            }
            goto loop_1;
        }
        return temp_v0;
    }
    return NULL;
}

AreaShape *AreaShape_FindByActor(Actor *owner)
{
    for (DListNode *n = g_AreaShapeList.next; n != &g_AreaShapeList; n = n->next) {
        AreaShape *shape = (AreaShape *)n->data;
        if (shape->owner == owner)
            return shape;
    }
    return 0;
}

AreaShape *AreaShape_FindByShape(void *data)
{
    for (DListNode *n = g_AreaShapeList.next; n != &g_AreaShapeList; n = n->next) {
        AreaShape *shape = (AreaShape *)n->data;
        if (shape->shape == data)
            return shape;
    }
    return 0;
}

AreaShape *AreaShape_FindByFieldObj(FieldObj *fieldObj)
{
    for (DListNode *n = g_AreaShapeList.next; n != &g_AreaShapeList; n = n->next) {
        AreaShape *shape = (AreaShape *)n->data;
        if (shape->fieldObj == fieldObj)
            return shape;
    }
    return 0;
}

void AreaShape_SetActive(unsigned int param_1, int param_2)
{
    unsigned int *puVar1;
    unsigned int uVar2;
    puVar1 = (unsigned int *)AreaShape_FindById(param_1);
    if (puVar1 != (unsigned int *)0x0) {
        if (!(param_2 == 0)) {
            uVar2 = (*puVar1) & 0xfffffffe;
        } else {
            uVar2 = (*puVar1) | 1;
        }
        *puVar1 = uVar2;
    }
    return;
}

void AreaShape_DeleteWithObj(AreaShape *areaShape)
{
    if (!(areaShape == 0)) {
        if (!(areaShape->fieldObj == 0)) {
            FieldObj_Delete(areaShape->fieldObj);
        }
        AreaShape_Delete(areaShape);
    }
    return;
}

void AreaShape_DeleteById(int arg0)
{
    int r0 = (int)AreaShape_FindById(arg0);
    AreaShape_DeleteWithObj((AreaShape *)r0);
}

void AreaShape_DeleteByFieldObj(int arg0)
{
    int r0 = (int)AreaShape_FindByFieldObj((FieldObj *)arg0);
    AreaShape_Delete((AreaShape *)r0);
}

typedef struct Sub2 {
    char pad[0x28];
    int id;
} Sub2;

AreaShape *AreaShape_FindByGroup(int id)
{
    int i;
    AreaShape *s = 0;
    for (i = 0; i < 4; i++) {
        FieldObjNode *n = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        n = n->next;
        while (n != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230)) {
            FieldObj *o = n->obj;
            n = n->next;
            if (o->flags & 0x1000) {
                s = AreaShape_FindByFieldObj(o);
                if (s && (((Sub2 *)s->shape)->id >> 16) == id)
                    return s;
            }
        }
    }
    return 0;
}

int AreaShape_RemoveGroup(void *a, int k)
{
    AreaShape *p = AreaShape_FindByGroup((int)a);
    if (p) {
        if (k)
            ((FieldObj *)p->fieldObj)->flags |= 0x40020;
        else
            ((FieldObj *)p->fieldObj)->flags |= 0x200020;
        AreaShape_Delete(p);
        return 1;
    }
    return 0;
}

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

extern "C" {
extern ActorMgr g_ActorMgr;
}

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
        for (it = ((FieldList **)g_FieldObjLists)[j]->list.Begin();
            it != ((FieldList **)g_FieldObjLists)[j]->list.End(); it = it->next) {
            FieldObj *o = (FieldObj *)it->data;
            if (o->markerId != -1) {
                AreaShape *t = (AreaShape *)AreaShape_FindById(o->markerId);
                if (t)
                    t->fieldObj = o;
            }
        }
    }
}
