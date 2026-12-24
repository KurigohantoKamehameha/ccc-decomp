#ifndef GAME_FIELD_SETTINGS_FUNCS_H
#define GAME_FIELD_SETTINGS_FUNCS_H

extern "C" {
void *FieldSettings_Ctor(void *self);
void FieldSettings_Dtor(void *p, int flag);
int FieldSettings_InitStatic(void);
}

#endif
