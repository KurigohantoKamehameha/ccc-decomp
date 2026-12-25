#ifndef GAME_MATERIAL_ANIM_FUNCS_H
#define GAME_MATERIAL_ANIM_FUNCS_H

typedef struct MaterialAnim MaterialAnim;
typedef struct MaterialAnimData MaterialAnimData;
typedef struct MaterialKey MaterialKey;
typedef struct ModelTexture ModelTexture;

#ifdef __cplusplus
extern "C" {
#endif
void MaterialAnim_ClearFlag(MaterialAnim *materialAnim, unsigned int m);
MaterialAnim *MaterialAnim_Ctor(MaterialAnim *materialAnim);
void MaterialAnim_Dtor(void *r, int flag);
void MaterialAnim_FindKey(MaterialAnim *materialAnim, int i, float t, MaterialKey **out);
int MaterialAnim_FindTrack(int *param_1, char *param_2);
float MaterialAnim_GetLength(MaterialAnim *materialAnim);
unsigned int MaterialAnim_GetValue(ModelTexture *modelTexture, ModelTexture *modelTexture2, unsigned int *param_4, float param_1);
int MaterialAnim_HasFlag(MaterialAnim *materialAnim, unsigned int m);
void MaterialAnim_LoadFile(MaterialAnim *materialAnim, char *src);
void MaterialAnim_LoadFileMode4(MaterialAnim *materialAnim, char *src);
void MaterialAnim_Release(MaterialAnim *materialAnim);
void MaterialAnim_Relocate(MaterialAnim *ppArg);
int MaterialAnim_SetData(MaterialAnim *materialAnim, MaterialAnimData *materialAnimData);
void MaterialAnim_SetFlag(MaterialAnim *materialAnim, unsigned int m);
#ifdef __cplusplus
}
#endif

#endif
