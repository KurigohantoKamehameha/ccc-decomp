// The bits of the PSP's buttons in PlatformPad. Not in platform.h, because the game has other things with these names.
#ifndef PORT_BUTTONS_H
#define PORT_BUTTONS_H

enum {
    PAD_SELECT = 0x0001,
    PAD_START = 0x0008,
    PAD_UP = 0x0010,
    PAD_RIGHT = 0x0020,
    PAD_DOWN = 0x0040,
    PAD_LEFT = 0x0080,
    PAD_L = 0x0100,
    PAD_R = 0x0200,
    PAD_TRIANGLE = 0x1000,
    PAD_CIRCLE = 0x2000,
    PAD_CROSS = 0x4000,
    PAD_SQUARE = 0x8000,
    PAD_DIRECTIONS = PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT
};

#endif
