#ifndef GAME_TRIGGER_GET_FUNCS_H
#define GAME_TRIGGER_GET_FUNCS_H

struct TriggerGet;

extern "C" {
void *TriggerGet_Ctor(void *arg0);
void TriggerGet_Draw(TriggerGet *triggerGet);
void TriggerGet_Dtor(TriggerGet *triggerGet, int f);
int TriggerGet_IsOpen(void);
void TriggerGet_LoadAssets(TriggerGet *triggerGet);
void TriggerGet_Open(void);
void TriggerGet_PlaySe(TriggerGet *triggerGet);
int TriggerGet_ReleasePack(TriggerGet *triggerGet);
void TriggerGet_RequestPack(TriggerGet *triggerGet);
void TriggerGet_Update(TriggerGet *triggerGet);
}

#endif
