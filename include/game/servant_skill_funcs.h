#ifndef GAME_SERVANT_SKILL_FUNCS_H
#define GAME_SERVANT_SKILL_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
int ServantSkill_Count(unsigned char variant, unsigned char includeSpecial);
int ServantSkill_Get(int character, Addr set, int group, int index, unsigned char unlock);
int ServantSkill_GetNew(void);
int ServantSkill_GetNth(int requested, unsigned char variant);
void ServantSkill_List(int *output, unsigned char mode);
#ifdef __cplusplus
}
#endif

#endif
