#ifndef GAME_ACTOR_KINDS_H
#define GAME_ACTOR_KINDS_H

// Actor::kind is side * 2 for a master and one more for the servant; all others count up from OTHER.
enum ActorKind {
    ACTOR_KIND_PLAYER = 0,
    ACTOR_KIND_SERVANT = 1,
    ACTOR_KIND_RIVAL_MASTER = 2,
    ACTOR_KIND_RIVAL_SERVANT = 3,
    ACTOR_KIND_OTHER = 4
};

#endif
