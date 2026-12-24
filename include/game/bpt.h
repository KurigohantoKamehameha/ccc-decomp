#ifndef GAME_BPT_H
#define GAME_BPT_H


typedef struct Bpt {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    void * f5C;
} Bpt;

#endif
