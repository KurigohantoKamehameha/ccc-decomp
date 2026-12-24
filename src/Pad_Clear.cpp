#include "game/pad_repeat.h"

extern "C" void Pad_Clear(PadRepeat *padRepeat)
{
    int i;
    for (i = 0; i < 16; i++) {
        padRepeat->buttons[i].state = 3;
        padRepeat->buttons[i].time = 0;
    }
    padRepeat->masked = 0xFFFF;
}
