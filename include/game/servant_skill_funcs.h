#ifndef GAME_SERVANT_SKILL_FUNCS_H
#define GAME_SERVANT_SKILL_FUNCS_H

extern "C" {
int ServantSkill_Count(unsigned char variant, unsigned char includeSpecial);
int ServantSkill_Get(int, int, int, int, unsigned char);
int ServantSkill_GetNew(void);
int ServantSkill_GetNth(int requested, unsigned char variant);
void ServantSkill_List(int *output, unsigned char mode);
}

#endif
