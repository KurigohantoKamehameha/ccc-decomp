#ifndef GAME_PLAYER_FUNCS_H
#define GAME_PLAYER_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int Player_GetSkillCount(void);
void Player_LoadModel(int model);
void Player_ReleaseModel(void);
void Player_SetAccessoryFlags(int accessoryFlags, int p1);
void Player_SetColors(int glassColor, int legColor);
void Player_SetCostume(int costumePart0, int costumePart1, int costumePart2);
int Player_UseItem(int category, int index);
int Player_UseSkill(void *skill, int arg);
#ifdef __cplusplus
}
#endif

#endif
