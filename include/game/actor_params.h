#ifndef GAME_ACTOR_PARAMS_H
#define GAME_ACTOR_PARAMS_H

typedef struct ActorParams {
    short f0, baseId, alternateId;
    short f6, f8, fA, fC;
    char padE[6];
    short f14, f16, f18, f1A, f1C, f1E;
    short f20, f22, ailmentResist, effectResist2, effectResist3, effectResist4, effectResist5, f2E;
    short f30, f32, f34, f36, f38, f3A, f3C, f3E;
    short f40;
    char pad42[6];
    int max;
    int f4C;
    int current;
    char pad54[4];
    int f58, f5C, f60, f64;
    char pad68[2];
    short flags;
} ActorParams;

#endif
