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
void FieldMap_Dtor(FieldMap *map, int f);
void FieldMap_FadeBack(unsigned int *map, unsigned int param_2);
void FieldMap_FadeDark(unsigned int *map, int param_2);
void FieldMap_Load(void *mapArg, int id, int arg2, int arg3);
void FieldMap_NewModels(FieldMap *map);
void FieldMap_Release(FieldMap *map);
void FieldMap_ReleasePak(FieldMap *map);
void FieldMap_RequestPak(FieldMap *state, int map);
void FieldMap_RestoreBloom(FieldMap *map);
void FieldMap_SaveBloom(FieldMap *map);
void FieldMap_SetColor(FieldMap *map, int v);
void FieldMap_Update(FieldMapView *view);
#ifdef __cplusplus
}
#endif

#endif
