#ifndef GAME_IF_MODEL_FUNCS_H
#define GAME_IF_MODEL_FUNCS_H

typedef struct IfModel IfModel;

#ifdef __cplusplus
extern "C" {
#endif
void IfModel_BeginLoad(IfModel *menu, int index);
void IfModel_Close(void);
void *IfModel_Ctor(IfModel *model, int index, int loop, int priority);
void IfModel_Draw(IfModel *model);
void IfModel_Dtor(IfModel *model, int flags);
int IfModel_IsLoading(void);
int IfModel_IsMotionDone(void);
int IfModel_IsOpen(void);
void IfModel_LoadAssets(IfModel *model);
void IfModel_LoadAssets2(void *model);
void IfModel_Open(int index, int loop, int priority);
void IfModel_ReleaseAllPacks(void);
void IfModel_RequestPack(int index);
void IfModel_Trap(void);
void IfModel_Unload(IfModel *model);
void IfModel_Update(void *model);
void IfModel_UpdateStub(void *arg0);
#ifdef __cplusplus
}
#endif

#endif
