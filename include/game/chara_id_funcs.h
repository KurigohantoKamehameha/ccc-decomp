#ifndef GAME_CHARA_ID_FUNCS_H
#define GAME_CHARA_ID_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int CharaId_IsSilentServant(int id);
int CharaId_FreeSoundBank(int arg0);
int CharaId_GetBase(int id);
int CharaId_GetClass(int kind);
int CharaId_GetClassName(int arg0);
int CharaId_GetHouguMotion(int id);
int CharaId_GetResourceIndex(int id);
int CharaId_GetSoundBank(int id);
void CharaId_GetVsImage(int kind, int *out);
int CharaId_HasAdvanceCam(int arg0);
int CharaId_HasReturnCam(int arg0);
int CharaId_IsEnemy(int p0);
int CharaId_IsMaster(int p0);
int CharaId_IsNpc(int p0);
int CharaId_IsServant(int arg0);
int CharaId_IsServantModel(int p0);
int CharaId_Kind(int id);
int CharaId_LoadSoundBank(int arg0);
#ifdef __cplusplus
}
#endif

#endif
