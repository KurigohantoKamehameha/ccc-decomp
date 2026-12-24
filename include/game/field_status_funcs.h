#ifndef GAME_FIELD_STATUS_FUNCS_H
#define GAME_FIELD_STATUS_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void FieldStatus_Add(int a0, int a1, int a2, int a3);
void FieldStatus_Exit(void);
void *FieldStatus_GetDuration(void *p, int arg1, int arg2);
int FieldStatus_GetFlags(void);
void FieldStatus_Init(void);
int FieldStatus_IsKnownType(int a);
void FieldStatus_Remove(int a);
void FieldStatus_Update(void);
#ifdef __cplusplus
}
#endif

#endif
