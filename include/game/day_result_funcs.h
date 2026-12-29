#ifndef GAME_DAY_RESULT_FUNCS_H
#define GAME_DAY_RESULT_FUNCS_H

typedef struct DayResult DayResult;

#ifdef __cplusplus
extern "C" {
#endif
DayResult *DayResult_Ctor(DayResult *result);
void DayResult_Draw(void *o);
void DayResult_DrawStats(DayResult *dayResult);
void DayResult_DrawTextAtPart(DayResult *dayResult, void *oArg, int x, int y, const char *name, int s, int c);
void DayResult_Dtor(DayResult *dayResult, int f);
void DayResult_Finish(void);
unsigned int DayResult_GetCharaFaces(DayResult *dayResult, unsigned int *param_2, unsigned int *param_3);
unsigned int DayResult_GetStatColor(DayResult *dayResult, int p1);
int DayResult_GetState(void);
void DayResult_LoadAssets(void);
void DayResult_SetCharaFaces(DayResult *dayResult);
void DayResult_SetNumberDigits(DayResult *dayResult);
void DayResult_SetState(DayResult *dayResult, int p1);
void DayResult_SetupMob(DayResult *dayResult);
void DayResult_Unload(void);
void DayResult_Update(DayResult *dayResult);
void DayResult_UpdateAnimation(DayResult *dayResult);
void DayResult_UpdateClose(DayResult *dayResult);
#ifdef __cplusplus
}
#endif

#endif
