#ifndef GAME_ACTOR_CALLBACK_FUNCS_H
#define GAME_ACTOR_CALLBACK_FUNCS_H

struct Actor;
struct ActorCallback;

extern "C" {
void ActorCallback_Call(ActorCallback *callback, int p1, int p2, int p3, int p4);
void ActorCallback_Clear(ActorCallback *callback);
ActorCallback *ActorCallback_Ctor(ActorCallback *callback);
void ActorCallback_Dtor(ActorCallback *callback, int f);
void ActorCallback_Set(ActorCallback *callback, Actor *owner, int handler);
}

#endif
