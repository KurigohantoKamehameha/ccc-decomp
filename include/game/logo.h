#ifndef GAME_LOGO_H
#define GAME_LOGO_H


typedef struct Logo {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    char surface[4];
    char pad54[0x1C];
    int color;
    char pad74[0x30];
    int flags;
    char padA8[0x4];
    int fadeTime;
    int fadeLength;
    int fadeFrom;
    int fadeTo;
    char padBC[0x4];
} Logo;

#endif
