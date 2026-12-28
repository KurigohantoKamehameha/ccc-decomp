#ifndef GAME_FIELD_TRIGGER_FUNCS_H
#define GAME_FIELD_TRIGGER_FUNCS_H

typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
void FieldTrigger_ClearCurrent(void);
int FieldTrigger_GetCurrent(void);
int FieldTrigger_GetCurrentActor(void);
int FieldTrigger_GetCurrentAndScript(Vec3WA *out);
int FieldTrigger_GetCurrentId(void);
int FieldTrigger_GetLastId(void);
int FieldTrigger_GetLeaveScript(void);
int FieldTrigger_GetScriptValue(void);
int FieldTrigger_GetScripts(void);
int FieldTrigger_GetZone(void);
int FieldTrigger_GetZoneLeaveScript(void);
void FieldTrigger_Init(void);
void FieldTrigger_Reset(void);
void FieldTrigger_SetCurrent(int current, int id);
void FieldTrigger_SetLastId(int id);
void FieldTrigger_SetLeaveScript(int script);
void FieldTrigger_SetScriptValue(int value);
void FieldTrigger_SetZone(int zone);
void FieldTrigger_SetZoneLeaveScript(int script);
#ifdef __cplusplus
}
#endif

#endif
