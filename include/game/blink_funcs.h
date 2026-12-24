#ifndef GAME_BLINK_FUNCS_H
#define GAME_BLINK_FUNCS_H

struct Actor;

extern "C" {
int Blink_GetRandomWait(Actor *actor);
int Blink_ShouldRepeat(Actor *actor);
}

#endif
