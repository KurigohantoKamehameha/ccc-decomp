#ifndef GAME_ACTION_FUNCS_H
#define GAME_ACTION_FUNCS_H

typedef struct Actor Actor;

#ifdef __cplusplus
extern "C" {
#endif
int Action_Apply(Actor *source, Actor *target, Actor *action, int *mode);
#ifdef __cplusplus
}
#endif

#endif
