#ifndef GAME_DAMAGE_FUNCS_H
#define GAME_DAMAGE_FUNCS_H

struct Actor;
struct Damage;
struct SkillDamage;

extern "C" {
int Damage_CalcItem(void *context, int power, Actor *source, Actor *target, Damage *hit, unsigned char drainMp);
int Damage_CalcMagic(Actor *source, Actor *target, SkillDamage *hit, unsigned char drainMp);
}

#endif
