#ifndef GAME_TUTORIAL_H
#define GAME_TUTORIAL_H


typedef struct Tutorial {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    int tutorialId;
    int state;
    int page;
    int pageCount;
    int fadeMode;
    int fadeTime;
    int fadeFrom;
    int fadeTo;
    int fadeColor;
} Tutorial;

#endif
