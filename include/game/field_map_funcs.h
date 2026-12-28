#ifndef GAME_FIELD_MAP_FUNCS_H
#define GAME_FIELD_MAP_FUNCS_H

typedef struct FieldMap FieldMap;
typedef struct FieldMapView FieldMapView;

#ifdef __cplusplus
extern "C" {
#endif
void *FieldMap_Ctor(FieldMap *map);
void FieldMap_DeleteModels(FieldMap *map);
void FieldMap_Draw(FieldMap *map);
void FieldMap_Dtor(FieldMap *map, int flags);
void FieldMap_FadeBack(unsigned int *map, unsigned int duration);
void FieldMap_FadeDark(unsigned int *map, int duration);
void FieldMap_Load(void *map, int id, int arg2, int arg3);
void FieldMap_NewModels(FieldMap *map);
void FieldMap_Release(FieldMap *map);
void FieldMap_ReleasePak(FieldMap *map);
void FieldMap_RequestPak(FieldMap *fieldMap, int mapId);
void FieldMap_RestoreBloom(FieldMap *map);
void FieldMap_SaveBloom(FieldMap *map);
void FieldMap_SetColor(FieldMap *map, int color);
void FieldMap_Update(FieldMapView *map);
#ifdef __cplusplus
}
#endif

#endif
