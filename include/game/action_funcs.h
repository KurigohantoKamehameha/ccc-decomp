#ifndef GAME_ACTION_FUNCS_H
#define GAME_ACTION_FUNCS_H

#include "game/action.h"

typedef struct Actor Actor;

#ifdef __cplusplus
extern "C" {
#endif
unsigned char Action_Apply(Actor *source, Actor *target, Action *action, int *mode);
void Action_GetTargets(ActionSource source, int *targetKind, int *target);
#ifdef __cplusplus
}
#endif

#endif
