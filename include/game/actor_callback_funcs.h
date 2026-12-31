#ifndef GAME_ACTOR_CALLBACK_FUNCS_H
#define GAME_ACTOR_CALLBACK_FUNCS_H

#include "game/addr.h"

typedef struct Actor Actor;
typedef struct ActorCallback ActorCallback;

#ifdef __cplusplus
extern "C" {
#endif
void ActorCallback_Call(ActorCallback *callback, int arg1, int arg2, int arg3, int arg4);
void ActorCallback_Clear(ActorCallback *callback);
ActorCallback *ActorCallback_Ctor(ActorCallback *callback);
void ActorCallback_Dtor(ActorCallback *callback, int f);
void ActorCallback_Set(ActorCallback *callback, Actor *owner, Addr handler);
#ifdef __cplusplus
}
#endif

#endif
