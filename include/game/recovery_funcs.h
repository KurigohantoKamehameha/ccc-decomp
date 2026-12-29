#ifndef GAME_RECOVERY_FUNCS_H
#define GAME_RECOVERY_FUNCS_H

typedef struct Actor Actor;
typedef struct Action Action;

#ifdef __cplusplus
extern "C" {
#endif
void Recovery_Apply(Actor *source, Actor *target, Action *amount, int mode, int value, int extra);
void Recovery_ApplyExact(Actor *actor, Action *amount, int mode, int value);
int Recovery_HealHp(Actor *source, Actor *target, int amount, unsigned char kind);
int Recovery_HealHpPercent(Actor *source, Actor *target, int percent, unsigned char arg3);
int Recovery_HealMp(Actor *unused, Actor *target, int amount, int percent, unsigned char random);
int Recovery_HealMpPercent(Actor *source, Actor *target, int percent, unsigned char arg3);
#ifdef __cplusplus
}
#endif

#endif
