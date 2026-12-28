#ifndef GAME_UV_ANIM_DATA_FUNCS_H
#define GAME_UV_ANIM_DATA_FUNCS_H

typedef struct Mat44 Mat44;
typedef struct UvAnimData UvAnimData;

#ifdef __cplusplus
extern "C" {
#endif
void *UvAnimData_Ctor(void *anim);
void UvAnimData_Dtor(UvAnimData *uvAnimData, int flag);
void UvAnimData_FindKeys(UvAnimData *uvAnimData, int id, void *prev, void *next, float time);
int UvAnimData_GetMatrix(UvAnimData *uvAnimData, int id, Mat44 *out, float time);
float UvAnimData_GetLength(UvAnimData *uvAnimData);
void UvAnimData_LoadFile(UvAnimData *uvAnimData, char *src);
void UvAnimData_LoadFileMode4(UvAnimData *uvAnimData, char *src);
void UvAnimData_Release(UvAnimData *uvAnimData);
void UvAnimData_Relocate(UvAnimData *uvAnimData);
#ifdef __cplusplus
}
#endif

#endif
