#ifndef GAME_AREA_SHAPE_FUNCS_H
#define GAME_AREA_SHAPE_FUNCS_H

typedef struct Actor Actor;
typedef struct AreaShape AreaShape;
typedef struct DesignMarker DesignMarker;
typedef struct FieldObj FieldObj;

#ifdef __cplusplus
extern "C" {
#endif
void AreaShape_Add(DesignMarker *designMarker);
void AreaShape_Delete(AreaShape *areaShape);
void AreaShape_DeleteAll(void);
void AreaShape_DeleteByFieldObj(FieldObj *fieldObj);
void AreaShape_DeleteById(int id);
void AreaShape_DeleteWithObj(AreaShape *areaShape);
AreaShape *AreaShape_FindByActor(Actor *owner);
AreaShape *AreaShape_FindByFieldObj(FieldObj *fieldObj);
AreaShape *AreaShape_FindByGroup(int id);
void *AreaShape_FindById(int id);
AreaShape *AreaShape_FindByShape(void *data);
void AreaShape_InitList(void);
void AreaShape_LinkObjects(void);
AreaShape *AreaShape_New(void *shape);
int AreaShape_RemoveGroup(int groupId, int flag);
void AreaShape_SetActive(unsigned int id, int active);
#ifdef __cplusplus
}
#endif

#endif
