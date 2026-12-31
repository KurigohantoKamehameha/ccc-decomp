#ifndef GAME_FIELD_TRIGGER_FUNCS_H
#define GAME_FIELD_TRIGGER_FUNCS_H

#include "game/addr.h"

typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
void FieldTrigger_ClearCurrent(void);
Addr FieldTrigger_GetCurrent(void);
Addr FieldTrigger_GetCurrentActor(void);
Addr FieldTrigger_GetCurrentAndScript(Vec3WA *out);
int FieldTrigger_GetCurrentId(void);
int FieldTrigger_GetLastId(void);
int FieldTrigger_GetLeaveScript(void);
int FieldTrigger_GetScriptValue(void);
Addr FieldTrigger_GetScripts(void);
Addr FieldTrigger_GetZone(void);
int FieldTrigger_GetZoneLeaveScript(void);
void FieldTrigger_Init(void);
void FieldTrigger_Reset(void);
void FieldTrigger_SetCurrent(Addr current, int id);
void FieldTrigger_SetLastId(int id);
void FieldTrigger_SetLeaveScript(int script);
void FieldTrigger_SetScriptValue(int value);
void FieldTrigger_SetZone(Addr zone);
void FieldTrigger_SetZoneLeaveScript(int script);
#ifdef __cplusplus
}
#endif

#endif
