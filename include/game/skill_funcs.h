#ifndef GAME_SKILL_FUNCS_H
#define GAME_SKILL_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct Actor Actor;
typedef struct SkillParams SkillParams;

#ifdef __cplusplus
extern "C" {
#endif
bool Skill_Apply(void *user, void *target, SkillParams *params, int *type);
int Skill_GetIcon(Addr id);
int Skill_GetMpCost(Addr id, Actor *actor, unsigned char force);
int Skill_IsBlocked(Addr skillId);
int Skill_IsInScope(int id, int scope);
int Skill_TryPayMp(Addr id, void *actor, unsigned char apply);
#ifdef __cplusplus
}
#endif

#endif
