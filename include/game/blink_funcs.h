#ifndef GAME_BLINK_FUNCS_H
#define GAME_BLINK_FUNCS_H

typedef struct Actor Actor;

#ifdef __cplusplus
extern "C" {
#endif
int Blink_GetRandomWait(Actor *actor);
int Blink_ShouldRepeat(Actor *actor);
#ifdef __cplusplus
}
#endif

#endif
