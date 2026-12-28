#ifndef GAME_SAVE_FUNCS_H
#define GAME_SAVE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void Save_ApplyLoaded(void);
void Save_FillMasterMp(void);
void Save_FillServantHpMp(void);
int Save_GetDifficulty(void);
void Save_InitNew(void);
void Save_LoadFromDialog(void);
void Save_RecalcParams(int level);
void Save_Reset(void);
int Save_SelectByPlayer(int id);
void Save_SetDifficulty(int difficulty);
void Save_SetObjective(int objective);
void Save_SetPlayer(int profile);
void Save_SetResumePoint(int mode, int area, int entryPoint);
void Save_SetServant(int id);
void Save_SnapshotParams(void);
void Save_StartNewGamePlus(void);
int Save_StepLevelUp(int *exp, int *level);
#ifdef __cplusplus
}
#endif

#endif
