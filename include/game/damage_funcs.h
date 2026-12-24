#ifndef GAME_DAMAGE_FUNCS_H
#define GAME_DAMAGE_FUNCS_H

typedef struct Actor Actor;
typedef struct Damage Damage;
typedef struct DamageView DamageView;
typedef struct SkillDamage SkillDamage;

#ifdef __cplusplus
extern "C" {
#endif
int Damage_CalcItem(void *context, int power, Actor *source, Actor *target, Damage *hit, unsigned char drainMp);
int Damage_CalcMagic(Actor *source, Actor *target, SkillDamage *hit, unsigned char drainMp);
int Damage_CalcPhysical(void *actor, void *b, DamageView *d);
#ifdef __cplusplus
}
#endif

#endif
