#ifndef GAME_FIELD_TRAP_FUNCS_H
#define GAME_FIELD_TRAP_FUNCS_H

#include "game/bool.h"

typedef struct Actor Actor;

#ifdef __cplusplus
extern "C" {
#endif
void FieldTrap_ClearPoisonOn(void);
void FieldTrap_ClearStunOn(void);
void FieldTrap_ClearZoneOn(void);
void FieldTrap_SetPoisonOn(void);
void FieldTrap_SetStunOn(void);
void FieldTrap_SetZoneOn(void);
void FieldTrap_ShowBlast(Actor *actor);
void FieldTrap_ShowHit(Actor *actor);
void FieldTrap_SpawnPoison(Actor *actor);
void FieldTrap_SpawnStun(Actor *actor);
void FieldTrap_SpawnStunTrap(Actor *actor);
#ifdef __cplusplus
bool FieldTrap_IsPoisonOn(void);
bool FieldTrap_IsStunOn(void);
bool FieldTrap_IsZoneOn(void);
}
#endif

#endif
