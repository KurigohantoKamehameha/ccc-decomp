#ifndef GAME_TRIGGER_USE_FUNCS_H
#define GAME_TRIGGER_USE_FUNCS_H

typedef struct TriggerUse TriggerUse;

#ifdef __cplusplus
extern "C" {
#endif
TriggerUse *TriggerUse_Ctor(TriggerUse *triggerUse);
void TriggerUse_Draw(TriggerUse *triggerUse);
void TriggerUse_Dtor(TriggerUse *triggerUse, int flags);
int TriggerUse_IsOpen(void);
void TriggerUse_LoadAssets(TriggerUse *triggerUse);
void TriggerUse_Open(void);
void TriggerUse_PlaySe(TriggerUse *triggerUse);
void TriggerUse_ReleasePack(TriggerUse *triggerUse);
void TriggerUse_RequestPack(TriggerUse *triggerUse);
void TriggerUse_Update(TriggerUse *triggerUse);
#ifdef __cplusplus
}
#endif

#endif
