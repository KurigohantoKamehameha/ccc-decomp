#ifndef GAME_TITLE_ADVICE_H
#define GAME_TITLE_ADVICE_H


typedef struct TitleAdvice {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    int f48;
    int f4C;
    int f50;
    int f54;
} TitleAdvice;

#endif
