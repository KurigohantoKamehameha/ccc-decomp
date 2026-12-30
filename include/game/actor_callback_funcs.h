#ifndef GAME_ACTOR_CALLBACK_FUNCS_H
#define GAME_ACTOR_CALLBACK_FUNCS_H

typedef struct Actor Actor;
typedef struct ActorCallback ActorCallback;

#ifdef __cplusplus
extern "C" {
#endif
void ActorCallback_Call(ActorCallback *callback, int arg1, int arg2, int arg3, int arg4);
void ActorCallback_Clear(ActorCallback *callback);
ActorCallback *ActorCallback_Ctor(ActorCallback *callback);
void ActorCallback_Dtor(ActorCallback *callback, int f);
void ActorCallback_Set(ActorCallback *callback, Actor *owner, int handler);
#ifdef __cplusplus
}
#endif

#endif
