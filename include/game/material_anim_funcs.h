#ifndef GAME_MATERIAL_ANIM_FUNCS_H
#define GAME_MATERIAL_ANIM_FUNCS_H

#include "game/ref.h"
#include "game/addr.h"

typedef struct MaterialAnim MaterialAnim;
typedef struct MaterialAnimData MaterialAnimData;
typedef struct MaterialKey MaterialKey;
typedef struct ModelTexture ModelTexture;

#ifdef __cplusplus
extern "C" {
#endif
void MaterialAnim_ClearFlag(MaterialAnim *materialAnim, UAddr mask);
MaterialAnim *MaterialAnim_Ctor(MaterialAnim *materialAnim);
void MaterialAnim_Dtor(void *anim, int flag);
void MaterialAnim_FindKey(MaterialAnim *materialAnim, int i, float t, MaterialKey **out);
int MaterialAnim_FindTrack(int *anim, char *name);
float MaterialAnim_GetLength(MaterialAnim *materialAnim);
unsigned int MaterialAnim_GetValue(ModelTexture *anim, ModelTexture *name, UAddr *outValue, float time);
int MaterialAnim_HasFlag(MaterialAnim *materialAnim, UAddr mask);
void MaterialAnim_LoadFile(MaterialAnim *materialAnim, char *src);
void MaterialAnim_LoadAtHeapEnd(MaterialAnim *materialAnim, char *src);
void MaterialAnim_Release(MaterialAnim *materialAnim);
void MaterialAnim_Relocate(MaterialAnim *anim);
int MaterialAnim_SetData(MaterialAnim *materialAnim, MaterialAnimData *materialAnimData);
void MaterialAnim_SetFlag(MaterialAnim *materialAnim, UAddr mask);
#ifdef __cplusplus
}
#endif

#endif
