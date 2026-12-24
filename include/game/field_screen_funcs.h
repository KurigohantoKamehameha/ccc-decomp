#ifndef GAME_FIELD_SCREEN_FUNCS_H
#define GAME_FIELD_SCREEN_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void FieldScreen_DrawWave(int arg0, int arg1, int arg2, int arg3);
void *FieldScreen_GetBarModePtr(int arg0, int arg1, int arg2, int arg3);
void *FieldScreen_GetScriptVar14Ptr(int arg0, int arg1, int arg2, int arg3);
void *FieldScreen_GetScriptVar15Ptr(int arg0, int arg1, int arg2, int arg3);
int FieldScreen_IsFadeDone(int arg0, int arg1, int arg2, int arg3);
int FieldScreen_IsFieldFadeDone(int arg0, int arg1, int arg2, int arg3);
int FieldScreen_ResetState(int arg0, int arg1, int arg2, int arg3);
void FieldScreen_SaveOrRestore(unsigned char restore);
void FieldScreen_SetFilterOn(unsigned char a);
void FieldScreen_StartFade(int a, int b, int c, int d);
void FieldScreen_StartFieldFade(int a, int b, int c, int arg3);
#ifdef __cplusplus
}
#endif

#endif
