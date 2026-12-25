#include "game/area_shape.h"
#include "game/actor.h"
#include "game/area_shape_funcs.h"
#include "game/area_shape_globals.h"
#include "game/d_list_funcs.h"
#include "game/design_parts.h"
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
    AreaShape *area = (AreaShape *)Mem_New(sizeof(AreaShape));
    DList_Init(&area->node);
    area->node.data = area;
    area->flags = 0;
    area->shape = (DesignMarker *)shape;
    area->fieldObj = 0;
    area->owner = 0;
    return area;
}

void AreaShape_Add(DesignMarker *designMarker)
{
    int r0 = (int)AreaShape_New(designMarker);
    DList_InsertBefore((DListNode *)&g_AreaShapeList, (DListNode *)(r0 + 16));
}

void AreaShape_DeleteAll(void)
{
    void *next;
    void *node;

    node = (*(void **)((char *)(&g_AreaShapeList) + 4));
    if (node != &g_AreaShapeList) {
        do {
            next = (*(void **)((char *)node + 4));
            AreaShape_Delete((AreaShape *)(*(int *)((char *)node + 0)));
            node = next;
        } while (node != &g_AreaShapeList);
    }
}

void AreaShape_Delete(AreaShape *areaShape)
{
    int p0 = (int)areaShape;
    DList_Remove((DListNode *)(p0 + 16));
    Mem_Free((void *)p0);
}

#define NULL 0

void *AreaShape_FindById(int id)
{
    void *shape;
    void *node;

    node = (*(void **)((char *)(&g_AreaShapeList) + 4));
    if (node != &g_AreaShapeList) {
    loop_1:
        shape = (*(void **)((char *)node + 0));
        if ((short)((((AreaShape *)shape)->shape->id) & 0xFFFF) != id) {
            node = (*(void **)((char *)node + 4));
            if (node == &g_AreaShapeList) {
                return NULL;
            }
            goto loop_1;
        }
        return shape;
    }
    return NULL;
}

AreaShape *AreaShape_FindByActor(Actor *owner)
{
    for (DListNode *node = g_AreaShapeList.next; node != &g_AreaShapeList; node = node->next) {
        AreaShape *shape = (AreaShape *)node->data;
        if (shape->owner == owner)
            return shape;
    }
    return 0;
}

AreaShape *AreaShape_FindByShape(void *data)
{
    for (DListNode *node = g_AreaShapeList.next; node != &g_AreaShapeList; node = node->next) {
        AreaShape *shape = (AreaShape *)node->data;
        if (shape->shape == data)
            return shape;
    }
    return 0;
}

AreaShape *AreaShape_FindByFieldObj(FieldObj *fieldObj)
{
    for (DListNode *node = g_AreaShapeList.next; node != &g_AreaShapeList; node = node->next) {
        AreaShape *shape = (AreaShape *)node->data;
        if (shape->fieldObj == fieldObj)
            return shape;
    }
    return 0;
}

void AreaShape_SetActive(unsigned int id, int active)
{
    unsigned int *shape;
    unsigned int flags;
    shape = (unsigned int *)AreaShape_FindById(id);
    if (shape != (unsigned int *)0x0) {
        if (!(active == 0)) {
            flags = (*shape) & 0xfffffffe;
        } else {
            flags = (*shape) | 1;
        }
        *shape = flags;
    }
}

void AreaShape_DeleteWithObj(AreaShape *areaShape)
{
    if (!(areaShape == 0)) {
        if (!(areaShape->fieldObj == 0)) {
            FieldObj_Delete(areaShape->fieldObj);
        }
        AreaShape_Delete(areaShape);
    }
}

void AreaShape_DeleteById(int id)
{
    int shape = (int)AreaShape_FindById(id);
    AreaShape_DeleteWithObj((AreaShape *)shape);
}

void AreaShape_DeleteByFieldObj(int fieldObj)
{
    int shape = (int)AreaShape_FindByFieldObj((FieldObj *)fieldObj);
    AreaShape_Delete((AreaShape *)shape);
}

AreaShape *AreaShape_FindByGroup(int id)
{
    int i;
    AreaShape *area = 0;
    for (i = 0; i < 4; i++) {
        FieldObjNode *node = (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230);
        node = node->next;
        while (node != (FieldObjNode *)(((char **)g_FieldObjLists)[i] + 0x230)) {
            FieldObj *fieldObj = node->obj;
            node = node->next;
            if (fieldObj->flags & 0x1000) {
                area = AreaShape_FindByFieldObj(fieldObj);
                if (area && (area->shape->id >> 16) == id)
                    return area;
            }
        }
    }
    return 0;
}

int AreaShape_RemoveGroup(void *groupId, int flag)
{
    AreaShape *area = AreaShape_FindByGroup((int)groupId);
    if (area) {
        if (flag)
            ((FieldObj *)area->fieldObj)->flags |= 0x40020;
        else
            ((FieldObj *)area->fieldObj)->flags |= 0x200020;
        AreaShape_Delete(area);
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
            Actor *actor = (Actor *)it->data;
            if (actor->linkId != -1) {
                AreaShape *area = (AreaShape *)AreaShape_FindById(actor->linkId);
                if (area)
                    area->owner = actor;
            }
        }
    }
    for (int j = 0; j < 4; j++) {
        for (it = ((FieldList **)g_FieldObjLists)[j]->list.Begin();
            it != ((FieldList **)g_FieldObjLists)[j]->list.End(); it = it->next) {
            FieldObj *fieldObj = (FieldObj *)it->data;
            if (fieldObj->markerId != -1) {
                AreaShape *area = (AreaShape *)AreaShape_FindById(fieldObj->markerId);
                if (area)
                    area->fieldObj = fieldObj;
            }
        }
    }
}
