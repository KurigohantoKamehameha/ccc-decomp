#ifndef GAME_PAD_H
#define GAME_PAD_H

typedef struct PadButton {
    int held;
    int pressed;
} PadButton;

typedef struct Pad {
    int f0;
    int f4;
    PadButton btn[12];
    char pad68[0xA0 - 0x68];
    float stickX;
    float fA4;
    float stickY;
    float fAC;
    int raw[1];
} Pad;

extern Pad g_Pad;

void Pad_Update(Pad *pad);

#endif
