#ifndef GAME_ACTOR_AI_PARAMS_H
#define GAME_ACTOR_AI_PARAMS_H

typedef struct ActorAiParams {
    float facingArc;
    float pathRange;
    float facingArc2;
    float pathRange2;
    int f10;
    int alertTime;
    float pathRange3;
    int dashDelayMin;
    int dashDelayMax;
    int dashChance;
    int pauseChance;
    int pauseTimeMin;
    int pauseTimeMax;
    int pauseDelayMin;
    int pauseDelayMax;
    float pathRange4;
} ActorAiParams;

#endif
