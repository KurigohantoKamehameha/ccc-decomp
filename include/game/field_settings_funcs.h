#ifndef GAME_FIELD_SETTINGS_FUNCS_H
#define GAME_FIELD_SETTINGS_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void *FieldSettings_Ctor(void *self);
void FieldSettings_Dtor(void *p, int flag);
int FieldSettings_InitStatic(void);
#ifdef __cplusplus
}
#endif

#endif
