#ifndef GAME_SKILL_ENTRY_FUNCS_H
#define GAME_SKILL_ENTRY_FUNCS_H

struct Item;

extern "C" {
int SkillEntry_GetIfUnlocked(Item *item, int n, bool any);
}

#endif
