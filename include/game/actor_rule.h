#ifndef GAME_ACTOR_RULE_H
#define GAME_ACTOR_RULE_H

typedef struct ActorRule {
    int buttonSet;
    unsigned int heldButtons;
    unsigned int buttons;
    unsigned int requiredOptions;
    int action;
    int needsFirstLockFree;
    int needsSecondLockFree;
    int costsMp;
} ActorRule;

#endif
