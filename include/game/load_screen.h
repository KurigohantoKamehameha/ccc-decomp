#ifndef GAME_LOAD_SCREEN_H
#define GAME_LOAD_SCREEN_H


typedef struct LoadScreen {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    void * mob;
    int flags;
    int ticks;
} LoadScreen;

#endif
