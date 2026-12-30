#ifndef GAME_TRIGGER_GET_FUNCS_H
#define GAME_TRIGGER_GET_FUNCS_H

typedef struct TriggerGet TriggerGet;

#ifdef __cplusplus
extern "C" {
#endif
TriggerGet *TriggerGet_Ctor(TriggerGet *triggerGet);
void TriggerGet_Draw(TriggerGet *triggerGet);
void TriggerGet_Dtor(TriggerGet *triggerGet, int flags);
int TriggerGet_IsOpen(void);
void TriggerGet_LoadAssets(TriggerGet *triggerGet);
void TriggerGet_Open(void);
void TriggerGet_PlaySe(TriggerGet *triggerGet);
void TriggerGet_ReleasePack(TriggerGet *triggerGet);
void TriggerGet_RequestPack(TriggerGet *triggerGet);
void TriggerGet_Update(TriggerGet *triggerGet);
#ifdef __cplusplus
}
#endif

#endif
