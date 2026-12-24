#include "game/pad_repeat.h"
#include "game/pad_funcs.h"

unsigned char Pad_IsFastRepeat(PadRepeat *padRepeat, int i)
{
    if (padRepeat->buttons[i].time < 0x20)
        return Pad_IsRepeat(padRepeat, i, 2, 0x10);
    return Pad_IsRepeat(padRepeat, i, 1, 0);
}
