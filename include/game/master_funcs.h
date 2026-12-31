#ifndef GAME_MASTER_FUNCS_H
#define GAME_MASTER_FUNCS_H

#include "game/addr.h"

typedef struct Actor Actor;

#ifdef __cplusplus
extern "C" {
#endif
void Master_ClearEquip(Actor *actor, int slot, unsigned char keepMp);
int Master_CountEquipSkills(Actor *actor, int scope);
void Master_GetEquipMpEffects(Actor *actor, int *first, int *second, int unused);
Addr Master_GetEquipSkill(Actor *actor, int index, int scope);
int Master_GetEquipSkillAt(Actor *actor, int index, int scope);
int Master_ScaleMpCost(int cost, Actor *actor);
void Master_SetEquip(Actor *actor, int slot, int category, int id, unsigned char keepMp);
#ifdef __cplusplus
}
#endif

#endif
