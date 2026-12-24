#include "game/pad_repeat.h"

extern "C" unsigned char Pad_IsRepeat(PadRepeat *, int, int, unsigned int);

extern "C" unsigned char Pad_IsFastRepeat(PadRepeat *p, int i)
{
    if (p->buttons[i].time < 0x20)
        return Pad_IsRepeat(p, i, 2, 0x10);
    return Pad_IsRepeat(p, i, 1, 0);
}
