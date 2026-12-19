#ifndef GAME_ACTOR_ACTION_H
#define GAME_ACTOR_ACTION_H

typedef struct ActionActor {
    char pad00[0xC];
    int kind;
    char pad10[0xC];
    unsigned status;
    char pad20[0xC];
    int requested, current, primary, secondary;
    unsigned options, pending, flags;
    int f48;
    char pad4C[0x14];
    float f60;
    char pad64[0x68];
    int fCC, fD0;
    char padD4[0x2C];
    char script[0x110];
    char pad210[0x514 - 0x210];
    float blend;
    char pad518[0x8DC - 0x518];
    unsigned *modelFlags;
    char pad8E0[0x54];
    struct ActionActor *partner;
    int *entries;
    int f93C;
    void *normal, *alternate;
} ActionActor;

#endif
