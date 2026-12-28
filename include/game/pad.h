#ifndef GAME_PAD_H
#define GAME_PAD_H

enum PadButtonId {
    PAD_SELECT = 0,
    PAD_START = 1,
    PAD_UP = 2,
    PAD_RIGHT = 3,
    PAD_DOWN = 4,
    PAD_LEFT = 5,
    PAD_L = 6,
    PAD_R = 7,
    PAD_TRIANGLE = 8,
    PAD_CIRCLE = 9,
    PAD_CROSS = 10,
    PAD_SQUARE = 11,
    PAD_STICK_UP = 12,
    PAD_STICK_RIGHT = 13,
    PAD_STICK_DOWN = 14,
    PAD_STICK_LEFT = 15,
    PAD_BUTTON_COUNT
};

// PadButton.pressed and PadRepeatButton.state are the same field and hold one of these.
enum PadButtonState {
    PAD_PRESSED = 0,
    PAD_HELD = 1,
    PAD_RELEASED = 2,
    PAD_IDLE = 3
};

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

#endif
