#ifndef GAME_FIELD_SETTINGS_FUNCS_H
#define GAME_FIELD_SETTINGS_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void *FieldSettings_Ctor(void *self);
void FieldSettings_Dtor(void *settings, int flags);
void FieldSettings_InitStatic(void);
#ifdef __cplusplus
}
#endif

#endif
