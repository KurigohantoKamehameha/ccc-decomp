#ifndef GAME_PROTOS_H
#define GAME_PROTOS_H

#ifdef __cplusplus
extern "C" {
#endif

void *Actor_BackupPos(void *);
int Actor_FindByName(int);
void *Actor_GetPos(void *, void *);
float Actor_GetYaw(void *);
void Actor_SetPosVec(void *, void *);
void Actor_SetRotY(void *, float);
int Battle_Get(void);
void *CharaData_Find(int);
int CharaRes_AllReady(void);
int Chara_GetHp(void *);
void Chara_GetKind(void *);
int Chara_GetMaxHp(void *);
void DList_Init(void *);
void DList_InsertAfter(void *, void *);
void DList_Remove(void *);
void Event_ReleasePakById(void *, int);
void Event_RequestPak(void *, void *, int, unsigned char, unsigned char);
void FieldMap_ReleasePak(void *);
int Field_HasFlag(int);
void *FileBuf_Ctor(void *);
void FileBuf_Dtor(int, int);
void FileBuf_Load(void *, int);
void FileBuf_Release(void *);
int FileRef_Free(void *);
int FileRef_Load(int, void *, int);
void FileRef_Set(void *, int, int);
void GameState_Set(int);
void *GfxCmd_New(int);
int GfxCmd_Push(void *, int, int);
int Gfx_DrawPoly(void *, int, int, int, int, int, float, float);
int Gfx_DrawSprite(int, int, int, int, int, int, float, float, float, float, float);
void *Heap_NewTaggedOrFail(void *, unsigned int, int, int, void *, int);
int InfoMatPop_IdToIndex(int);
void Layout_ClearFlags(void *, int);
void *Layout_Ctor(void *, int, int, int);
void Layout_Draw(void *);
void Layout_DrawText(void *, void *, void *, void *, unsigned int, int, unsigned int);
void Layout_Dtor(int, int);
int Layout_GetPartColorNamed(void *, int, int, int);
void *Layout_Init(void *);
int Layout_IsMotionStop(void *);
void Layout_PlayMotion(void *, int, unsigned char, unsigned char);
void Layout_SetFlags(void *, unsigned int);
int Layout_SetPart(int, int, int);
void Layout_SetPartColor(void *, int, int);
int Layout_SetPartNamed(void *, int, int);
void Mem_FreeHeap3(void *);
void *Mob_CreateOrFail(int, void *, int, unsigned int, void *);
void Mob_Delete(void *);
void Mob_SetFrame(void *, int);
void Mob_SetPartFrame(void *, int, int);
int Pak_ReleaseByName(int);
void *Path_StripExt(void *, void *);
void *ResTable_Add(void *, int);
void ResTable_Remove(int);
void *Script_MemRef(void *, int, int);
void *Script_ReadOpOperand(void *, void *, void *);
void *Script_ReadOpOperands2(void *, void *, void *, void *);
void *Script_ReadOperand(void *, void *, void *);
void *Sg_GetCharaCode(int, int, int, int);
int Sg_IsUnlocked(int, int, int, int);
int Sound_PlaySeIndex(void *, int, unsigned char, int, int, int);
void *Surface_Ctor(void *);
void Surface_Dtor(void *, int);
void Surface_SetResource(void *, int);
void *TexBank_Get(int);
void *TexBank_GetImage(int);
int Text_Draw(float, float, int, int, void *, int, unsigned int, float, float, int, unsigned int, int, int, int, int);
void *Vfpu_Mat4Identity(void *);
void *Vfpu_Mat4Mul(void *, void *, void *);
float Vfpu_Sqrtf(float);
void *Vfpu_Vec3Add(void *, void *, void *);
void *Vfpu_Vec3Normalize(void *, void *);
void *Vfpu_Vec3Scale(void *, void *, float);
void *Vfpu_Vec3Sub(void *, void *, void *);

#ifdef __cplusplus
}
#endif

#endif
