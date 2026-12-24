#ifndef GAME_FIELD_TRAP_FUNCS_H
#define GAME_FIELD_TRAP_FUNCS_H

struct Actor;

extern "C" {
void FieldTrap_ClearPoisonOn(void);
void FieldTrap_ClearStanOn(void);
void FieldTrap_ClearZoneOn(void);
bool FieldTrap_IsPoisonOn(void);
bool FieldTrap_IsStanOn(void);
bool FieldTrap_IsZoneOn(void);
void FieldTrap_SetPoisonOn(void);
void FieldTrap_SetStanOn(void);
void FieldTrap_SetZoneOn(void);
void FieldTrap_ShowBlast(Actor *actor);
void FieldTrap_ShowHit(Actor *actor);
void FieldTrap_SpawnPoison(Actor *actor);
void FieldTrap_SpawnStanTrap(Actor *actor);
}

#endif
