#ifndef GAME_SKILL_FUNCS_H
#define GAME_SKILL_FUNCS_H

struct Actor;

extern "C" {
int Skill_GetIcon(int id);
int Skill_GetMpCost(int id, Actor *actor, unsigned char force);
int Skill_IsBlocked(int arg0);
int Skill_IsInScope(int p0, int p1);
int Skill_TryPayMp(int id, void *actor, unsigned char apply);
}

#endif
