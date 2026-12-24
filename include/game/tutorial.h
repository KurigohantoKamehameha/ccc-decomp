#ifndef GAME_TUTORIAL_H
#define GAME_TUTORIAL_H


typedef struct Tutorial {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    int f5C;
    int f60;
    int f64;
    int f68;
} Tutorial;

#endif
