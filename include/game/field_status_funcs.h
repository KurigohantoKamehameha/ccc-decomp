#ifndef GAME_FIELD_STATUS_FUNCS_H
#define GAME_FIELD_STATUS_FUNCS_H

extern "C" {
void FieldStatus_Add(int a0, int a1, int a2, int a3);
void FieldStatus_Exit(int a, int b, int c, int d);
void *FieldStatus_GetDuration(void *p, int arg1, int arg2);
int FieldStatus_GetFlags(int a, int b, int c, int d);
void FieldStatus_Init(int a, int b, int c, int d);
int FieldStatus_IsKnownType(int a);
void FieldStatus_Remove(int a, int b, int c, int d);
void FieldStatus_Update(int a, int b, int c, int d);
}

#endif
