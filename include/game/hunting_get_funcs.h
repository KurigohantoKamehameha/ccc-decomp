#ifndef GAME_HUNTING_GET_FUNCS_H
#define GAME_HUNTING_GET_FUNCS_H

typedef struct HuntingGet HuntingGet;

#ifdef __cplusplus
extern "C" {
#endif
HuntingGet *HuntingGet_Ctor(HuntingGet *huntingGet, int state);
void HuntingGet_Draw(HuntingGet *huntingGet);
void HuntingGet_Dtor(HuntingGet *huntingGet, int flags);
int HuntingGet_GetMotion(HuntingGet *huntingGet, int isClosing);
int HuntingGet_IsOpen(void);
int HuntingGet_IsWaiting(void);
void HuntingGet_Open(int item);
void HuntingGet_PlaySe(HuntingGet *huntingGet);
void HuntingGet_RequestPack(HuntingGet *huntingGet);
void HuntingGet_SetFlag2(void);
void HuntingGet_Unload(HuntingGet *huntingGet);
void HuntingGet_Update(HuntingGet *huntingGet);
#ifdef __cplusplus
}
#endif

#endif
