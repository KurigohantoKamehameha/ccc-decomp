#ifndef GAME_CHARA_ID_FUNCS_H
#define GAME_CHARA_ID_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
int CharaId_IsSilentServant(int id);
int CharaId_FreeSoundBank(int id);
int CharaId_GetBase(int id);
int CharaId_GetClass(int kind);
Addr CharaId_GetClassName(int id);
int CharaId_GetHouguMotion(int id);
int CharaId_GetResourceIndex(int id);
int CharaId_GetSoundBank(int id);
void CharaId_GetVsImage(int kind, int *out);
int CharaId_HasAdvanceCam(int arg0);
int CharaId_HasReturnCam(int arg0);
int CharaId_IsEnemy(int id);
int CharaId_IsMaster(int id);
int CharaId_IsNpc(int id);
int CharaId_IsServant(int id);
int CharaId_IsServantModel(int id);
int CharaId_Kind(int id);
int CharaId_LoadSoundBank(int id);
#ifdef __cplusplus
}
#endif

#endif
