#ifndef GAME_MASTER_FUNCS_H
#define GAME_MASTER_FUNCS_H

typedef struct Actor Actor;

#ifdef __cplusplus
extern "C" {
#endif
void Master_ClearEquip(int p0, int slot, int p2);
int Master_CountEquipSkills(Actor *actor, int kind);
void Master_GetEquipMpEffects(Actor *actor, int *arg1, int *arg2, int arg3);
int Master_GetEquipSkill(Actor *actor, int n, int kind);
int Master_GetEquipSkillAt(Actor *actor, int i, int kind);
int Master_ScaleMpCost(int value, Actor *actor);
void Master_SetEquip(Actor *actor, int slot, int a, int b, unsigned char keep);
#ifdef __cplusplus
}
#endif

#endif
