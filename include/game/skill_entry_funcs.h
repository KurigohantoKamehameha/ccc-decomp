#ifndef GAME_SKILL_ENTRY_FUNCS_H
#define GAME_SKILL_ENTRY_FUNCS_H

typedef struct Item Item;

#ifdef __cplusplus
extern "C" {
#endif
#ifdef __cplusplus
int SkillEntry_GetIfUnlocked(Item *item, int level, unsigned char ignoresLevel);
}
#endif

#endif
