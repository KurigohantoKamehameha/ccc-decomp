#ifndef GAME_ACTOR_EFFECTS_H
#define GAME_ACTOR_EFFECTS_H

typedef struct AttackOwner {
    char pad00[0x1B90];
    void *identity;
    void *attack;
    char pad1B98[0x4A];
    unsigned char special;
} AttackOwner;

#endif
