#ifndef GAME_LOGO_H
#define GAME_LOGO_H


typedef struct Logo {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    char f50[4];
    char pad54[0x1C];
    int f70;
    char pad74[0x30];
    int fA4;
    char padA8[0x4];
    int fAC;
    int fB0;
    int fB4;
    int fB8;
    char padBC[0x4];
} Logo;

#endif
