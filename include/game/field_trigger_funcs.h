#ifndef GAME_FIELD_TRIGGER_FUNCS_H
#define GAME_FIELD_TRIGGER_FUNCS_H

struct Vec3WA;

extern "C" {
void FieldTrigger_ClearCurrent(int a, int b, int c, int d);
int FieldTrigger_GetCurrent(void);
int FieldTrigger_GetCurrentActor(void);
int FieldTrigger_GetCurrentAndScript(Vec3WA *p0Arg);
int FieldTrigger_GetCurrentId(void);
int FieldTrigger_GetLastId(void);
int FieldTrigger_GetLeaveScript(void);
int FieldTrigger_GetScriptValue(void);
int FieldTrigger_GetScripts(void);
int FieldTrigger_GetZone(void);
int FieldTrigger_GetZoneLeaveScript(void);
void FieldTrigger_Init(int a, int b, int c, int d);
void FieldTrigger_Reset(int a, int b, int c, int d);
void FieldTrigger_SetCurrent(int p0, int p1);
void FieldTrigger_SetLastId(int x);
void FieldTrigger_SetLeaveScript(int x);
void FieldTrigger_SetScriptValue(int x);
void FieldTrigger_SetZone(int a, int b, int c, int d);
void FieldTrigger_SetZoneLeaveScript(int x);
}

#endif
