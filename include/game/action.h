#ifndef GAME_ACTION_H
#define GAME_ACTION_H

enum ActionSourceKind {
    ACTION_SOURCE_ITEM,
    ACTION_SOURCE_SKILL
};

// The item or master skill that an action uses.
typedef struct ActionSource {
    int kind;
    int category;
    int item;
    int skill;
} ActionSource;

typedef struct Action {
    unsigned char preview;
    ActionSource source;
    int hp;
    int mp;
    int reduction;
    unsigned char recovery;
    int effects[6];
    float resistance;
    int defense;
} Action;

#ifdef __cplusplus
struct EmptyAction : Action {
    EmptyAction()
    {
        source.kind = -1;
        source.skill = -1;
        source.item = -1;
        source.category = -1;
        preview = 0;
        mp = 0;
        hp = 0;
        reduction = 0;
        recovery = 0;
        defense = 0;
        effects[5] = 0;
        effects[4] = 0;
        effects[3] = 0;
        effects[2] = 0;
        effects[1] = 0;
        effects[0] = 0;
        resistance = 0;
    }
};
#endif

#endif
