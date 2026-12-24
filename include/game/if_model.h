#ifndef GAME_IF_MODEL_H
#define GAME_IF_MODEL_H


typedef struct IfModel {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    int mob;
    int f4C;
    int state;
    int f54;
    int f58;
} IfModel;

#endif
