#ifndef GAME_ACTION_FUNCS_H
#define GAME_ACTION_FUNCS_H

struct Actor;

extern "C" {
int Action_Apply(Actor *source, Actor *target, Actor *action, int *mode);
}

#endif
