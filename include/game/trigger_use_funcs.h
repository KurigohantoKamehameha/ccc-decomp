#ifndef GAME_TRIGGER_USE_FUNCS_H
#define GAME_TRIGGER_USE_FUNCS_H

struct TriggerUse;

extern "C" {
void *TriggerUse_Ctor(void *arg0);
void TriggerUse_Draw(TriggerUse *triggerUse);
void TriggerUse_Dtor(TriggerUse *triggerUse, int f);
int TriggerUse_IsOpen(void);
void TriggerUse_LoadAssets(TriggerUse *triggerUse);
void TriggerUse_Open(void);
void TriggerUse_PlaySe(TriggerUse *triggerUse);
int TriggerUse_ReleasePack(TriggerUse *triggerUse);
void TriggerUse_RequestPack(TriggerUse *triggerUse);
void TriggerUse_Update(TriggerUse *triggerUse);
}

#endif
