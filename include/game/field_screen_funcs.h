#ifndef GAME_FIELD_SCREEN_FUNCS_H
#define GAME_FIELD_SCREEN_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void FieldScreen_DrawWave(void);
void *FieldScreen_GetBarModePtr(void);
void *FieldScreen_GetScriptVar14Ptr(void);
void *FieldScreen_GetScriptVar15Ptr(void);
int FieldScreen_IsFadeDone(void);
int FieldScreen_IsFieldFadeDone(void);
void FieldScreen_ResetState(void);
void FieldScreen_SaveOrRestore(unsigned char restore);
void FieldScreen_SetFilterOn(unsigned char a);
void FieldScreen_StartFade(int a, int b, int c, int d);
void FieldScreen_StartFieldFade(int a, int b, int c);
#ifdef __cplusplus
}
#endif

#endif
