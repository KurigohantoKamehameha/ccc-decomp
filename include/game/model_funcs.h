#ifndef GAME_MODEL_FUNCS_H
#define GAME_MODEL_FUNCS_H

#include "game/ref.h"
#include "game/addr.h"
#include "game/bool.h"

typedef struct BoneTweens BoneTweens;
typedef struct MaterialAnim MaterialAnim;
typedef struct MaterialTween MaterialTween;
typedef struct Model Model;
typedef struct ModelBone ModelBone;
typedef struct Motion Motion;
typedef struct Node Node;
typedef struct TexRef TexRef;
typedef struct Vec2W Vec2W;
typedef struct Vec3 Vec3;
typedef struct Vec3W Vec3W;
typedef struct Vec4 Vec4;

#ifdef __cplusplus
extern "C" {
#endif
void Model_AddMotion(Model *model, Motion *motion);
void Model_AdvanceMotion(Model *model);
void Model_BuildBindPose(Model *model);
int Model_BuildDrawLists(Model *model);
unsigned int *Model_BuildMaterialCmd(Model *model, unsigned int *cmd, int idx);
void Model_BuildMatrix(Model *model);
void Model_BuildYawMatrix(void *, float);
void Model_ClearFlags(Model *model, unsigned int mask);
void Model_ClearMaterialAnim(Model *model);
void Model_ClearMotions(Model *model);
void Model_CopyAnims(Model *model, Model *model2);
void Model_CreateInstanceData(Model *model, unsigned char tagged);
void Model_CreateTextures(Model *model);
void *Model_Ctor(void *model);
void Model_DeleteTextures(Model *model);
void Model_DisableBoneOffsets(Model *model);
void Model_Draw(Model *model);
void Model_DrawLists(Model *model);
void Model_DrawMesh(void *, void *);
void Model_DrawMeshes(Model *model);
void Model_DrawSorted(Model *model);
void Model_Dtor(Model *model, int flag);
int Model_EmitMaterial(Model *model, int idx);
unsigned int *Model_EmitTextureImage(Model *model, unsigned int *cmd, int idx);
void Model_EnableBoneOffsets(Model *model);
int Model_EnableClip(Model *model);
void Model_EnableMaterialTween(Model *model, const char *name);
ModelBone *Model_FindBaseBone(Model *model, int id);
Addr Model_FindBone(Model *model, int id);
int Model_FindBoneByName(Model *model, const char *name);
Addr Model_FindBoneIndex(Model *model, int id);
int Model_FindChildBones(Model *model, ModelBone *modelBone, void *out, int *count);
int Model_FindMaterialIndex(Model *model, const char *name);
char *Model_FindMesh(Addr model, char *name);
Addr Model_FindTexture(void *model, Addr name);
int Model_FindTextureIndex(Model *model, const char *name);
int Model_FindTextureIndexLike(Model *model, const char *name);
Addr Model_FindTextureLike(Model *model, const char *name);
void Model_FreeBoneTweens(Model *model);
void Model_FreeMaterialTweens(Model *model);
void Model_FreeMemory(Model *unused, void *ptr);
ModelBone *Model_GetBone(Model *model, Addr i);
ModelBone *Model_GetBoneById(Model *model, int id);
int Model_GetBoneId(Model *model, int i);
void *Model_GetBoneMatrix(Model *model, Addr i);
Vec3 Model_GetBoneOffset(Model *model, int idx);
BoneTweens *Model_GetBoneTween(Model *model, const char *name);
void Model_GetBoneWorldMatrix(Model *model, void *, void *);
void Model_GetBoundSphere(Model *model, Vec3 *outPos, float *outW);
void Model_GetBounds(Model *model, Vec4 *hi, Vec4 *lo);
int Model_GetMaterialCmdCount(Model *model, int i);
MaterialTween *Model_GetMaterialTween(Model *model, const char *name);
Addr Model_GetPaletteFormat(Model *model, int i);
int Model_GetPaletteKind(Model *model, int i);
void *Model_GetPosition(Model *model, void *out);
float *Model_GetRotation(REF(char) *p, void *out);
Addr Model_GetSkinMatrix(Model *model, int index);
int Model_GetTexCmdCount(Model *model, int i);
Addr Model_GetTexture(Model *model, int i);
Addr Model_GetTextureAt(Model *model, int i);
int Model_GetTextureCount(Model *model);
Addr Model_GetVertexFormat(Model *model, int b, int i);
void Model_GetWorldMatrixById(Model *model, int id, void *x);
void Model_InitFrom(Model *model, Model *src, unsigned int flags, unsigned char tagged);
void Model_Load(unsigned int *model, UAddr path, unsigned int flags, unsigned char tagged);
void Model_MakePaletteGray(Model *model, int i);
void Model_MakePaletteSepia(Model *model, int i);
void *Model_NewMemoryOrFail(Model *model, unsigned int size);
void *Model_NewTaggedMemoryOrFail(Model *model, unsigned int size);
int Model_PatchMaterialCmd(Model *o, unsigned int *cmd, int idx, unsigned char *fade);
void Model_PlayMotion(Model *model, int kind, int key, bool loop, bool fade, float time);
void Model_PlayMotionRange(Model *model, int kind, int key, bool loop, bool fade, float start, float end, float speed, float blend);
void Model_QueueDraw(Model *model);
void Model_RebuildBone(void *, int);
void Model_RebuildBoneTreePruned(Model *model, int id, int *skipIds, int count);
void Model_RebuildBoneTreeSkipping(void *m, int root, int *list, int n, unsigned char skip);
void Model_RebuildBonesPruned(void *model, int rootId, Addr skipIds, int count);
void Model_RebuildBonesSkipping(Addr model, unsigned int rootId, UAddr skipIds, unsigned int count);
void Model_ReleaseDrawLists(Model *model);
void Model_Relocate(Model *model);
void Model_RelocateMorph(Model *model);
void Model_RemoveMotion(Model *model, Motion *v);
void Model_ReplaceTexture(Model *model, char *name, TexRef *texRef);
void Model_ResetPlayback(void *model);
void Model_RestoreTexture(Model *model, char *name);
void Model_SetBaseModel(Model *model, Model *model2);
void Model_SetBoneMatrices(void *model, unsigned char record, int *indices, int count);
void Model_SetBoneMatrix(void *model, Addr bone, const void *matrix);
void Model_SetBoneWorldMatrix(void *, void *, void *);
void Model_SetColorAnim(Model *model, Addr anim);
void Model_SetColorAnimSpeed(Model *model, float speed);
void Model_SetFlags(Model *model, unsigned int mask);
void Model_SetFog(Model *model, float fogNear, float fogFar, int fogColor);
void Model_SetMaterialAlpha(Model *model, int i, unsigned char alpha);
void Model_SetMaterialAlphaByName(Model *model, Addr name, unsigned char alpha);
void Model_SetMaterialAnim(Model *model, MaterialAnim *anim);
void Model_SetMaterialAnimSpeed(Model *model, float speed);
void Model_SetMeshVisible(Model *model, int i, unsigned char on);
void Model_SetPartVisible(Model *model, int i, unsigned char on);
void Model_SetPartVisibleByName(Model *model, const char *name, unsigned char on);
void Model_SetRootMode(Model *model, int mode);
void Model_SetScale(Model *model, float scale);
void Model_SetUvAnim(Model *model, int *anim);
void Model_SetUvAnimSpeed(Model *model, float speed);
void Model_ShowMesh(Model *model, const char *name, unsigned char show);
void Model_StartBoneTween(Model *model, const char *name, int idx, int mode, int duration, Vec3W *from, Vec3W *to, Vec3W *step);
void Model_StartColorTween(Addr model, Addr name, int mode, int duration, int from, int to, int step);
void Model_StartUvTween(Addr model, Addr name, int mode, int duration, Vec2W *from, Vec2W *to, Vec2W *step, float angleFrom, float angleTo, float angleStep);
void Model_Unload(Model *model);
void Model_Update(Model *model);
void Model_UpdateAnims(Model *model);
void Model_UpdateBoneTweens(Model *model);
void Model_UpdateDrawLists(Model *model);
void Model_UpdateMaterialAnim(Model *model);
void Model_UpdateMaterialTweens(Model *model);
void Model_UpdateMotion(Model *model);
void Model_UpdateTweens(Model *model);
#ifdef __cplusplus
bool Model_IsMotionDone(Model *model);
}
#endif

#endif
