#ifndef GAME_ACTOR_AI_PARAMS_H
#define GAME_ACTOR_AI_PARAMS_H

typedef struct ActorAiParams {
    char pad0[0x1C];
    int dashDelayMin;
    int dashDelayMax;
    int dashChance;
    int pauseChance;
    int pauseTimeMin;
    int pauseTimeMax;
    int pauseDelayMin;
    int pauseDelayMax;
} ActorAiParams;

#endif
