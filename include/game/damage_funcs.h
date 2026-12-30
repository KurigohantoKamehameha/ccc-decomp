#ifndef GAME_DAMAGE_FUNCS_H
#define GAME_DAMAGE_FUNCS_H

#include "game/bool.h"

typedef struct Actor Actor;
typedef struct Action Action;
typedef struct DamageView DamageView;
typedef struct SkillDamage SkillDamage;

#ifdef __cplusplus
extern "C" {
#endif
unsigned char Damage_CalcItem(void *context, int power, Actor *source, Actor *target, Action *hit, unsigned char drainMp);
bool Damage_CalcMagic(Actor *source, Actor *target, SkillDamage *hit, unsigned char drainMp);
bool Damage_CalcPhysical(void *actor, void *b, DamageView *d);
#ifdef __cplusplus
}
#endif

#endif
