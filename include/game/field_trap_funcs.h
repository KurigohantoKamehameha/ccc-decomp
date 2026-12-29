#ifndef GAME_FIELD_TRAP_FUNCS_H
#define GAME_FIELD_TRAP_FUNCS_H

#include "game/bool.h"

typedef struct Actor Actor;

#ifdef __cplusplus
extern "C" {
#endif
void FieldTrap_ClearPoisonOn(void);
void FieldTrap_ClearStanOn(void);
void FieldTrap_ClearZoneOn(void);
void FieldTrap_SetPoisonOn(void);
void FieldTrap_SetStanOn(void);
void FieldTrap_SetZoneOn(void);
void FieldTrap_ShowBlast(Actor *actor);
void FieldTrap_ShowHit(Actor *actor);
void FieldTrap_SpawnPoison(Actor *actor);
void FieldTrap_SpawnStan(Actor *actor);
void FieldTrap_SpawnStanTrap(Actor *actor);
#ifdef __cplusplus
bool FieldTrap_IsPoisonOn(void);
bool FieldTrap_IsStanOn(void);
bool FieldTrap_IsZoneOn(void);
}
#endif

#endif
