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
void FieldScreen_SetFilterOn(unsigned char enabled);
void FieldScreen_StartFade(int fromColor, int toColor, int duration, int layer);
void FieldScreen_StartFieldFade(int fromColor, int toColor, int duration);
#ifdef __cplusplus
}
#endif

#endif
