#ifndef GAME_ACTOR_FLAG_GROUPS_H
#define GAME_ACTOR_FLAG_GROUPS_H

typedef struct {
    char pad00[0x1C];
    unsigned int status;
    char pad20[0x1C];
    unsigned int flags[4];
} FlagActor;

typedef struct ActorNode {
    FlagActor *actor;
    struct ActorNode *next;
} ActorNode;

typedef struct {
    ActorNode head;
    char pad08[0x1C10 - 8];
} ActorGroup;

extern struct {
    char pad00[0x910];
    ActorGroup groups[4];
} g_ActorMgr;

#endif
