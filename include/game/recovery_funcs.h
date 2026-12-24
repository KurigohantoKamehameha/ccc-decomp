#ifndef GAME_RECOVERY_FUNCS_H
#define GAME_RECOVERY_FUNCS_H

typedef struct Actor Actor;
typedef struct Recovery Recovery;

#ifdef __cplusplus
extern "C" {
#endif
void Recovery_Apply(Actor *source, Actor *target, Recovery *amount, int mode, int value, int extra);
void Recovery_ApplyExact(Actor *actor, Recovery *amount, int mode, int value);
int Recovery_HealHp(Actor *source, Actor *target, int amount, unsigned char kind);
int Recovery_HealHpPercent(Actor *actor, Actor *actor2, int b, unsigned char arg3);
int Recovery_HealMp(Actor *unused, Actor *state, int a, int b, unsigned char random);
int Recovery_HealMpPercent(Actor *actor, Actor *actor2, int b, unsigned char arg3);
#ifdef __cplusplus
}
#endif

#endif
