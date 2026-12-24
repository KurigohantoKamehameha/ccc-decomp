#ifndef GAME_MATERIAL_ANIM_FUNCS_H
#define GAME_MATERIAL_ANIM_FUNCS_H

struct MaterialAnim;
struct MaterialAnimData;
struct MaterialKey;
struct ModelTexture;

extern "C" {
void MaterialAnim_ClearFlag(MaterialAnim *materialAnim, unsigned int m);
MaterialAnim *MaterialAnim_Ctor(MaterialAnim *materialAnim);
void MaterialAnim_Dtor(void *r, int flag);
void MaterialAnim_FindKey(MaterialAnim *materialAnim, int i, float t, MaterialKey **out);
int MaterialAnim_FindTrack(int *param_1, char *param_2);
float MaterialAnim_GetLength(MaterialAnim *materialAnim);
unsigned int MaterialAnim_GetValue(float param_1, ModelTexture *modelTexture, ModelTexture *modelTexture2, unsigned int *param_4);
int MaterialAnim_HasFlag(MaterialAnim *materialAnim, unsigned int m);
void MaterialAnim_LoadFile(MaterialAnim *materialAnim, char *src);
void MaterialAnim_LoadFileMode4(MaterialAnim *materialAnim, char *src);
void MaterialAnim_Release(MaterialAnim *materialAnim);
void MaterialAnim_Relocate(MaterialAnim *ppArg);
int MaterialAnim_SetData(MaterialAnim *materialAnim, MaterialAnimData *materialAnimData);
void MaterialAnim_SetFlag(MaterialAnim *materialAnim, unsigned int m);
}

#endif
