#include "game/pad_repeat.h"

extern "C" unsigned char Pad_IsRepeat(PadRepeat *, int, int, unsigned int);

extern "C" unsigned char Pad_IsMenuRepeat(PadRepeat *p, int i)
{
    return Pad_IsRepeat(p, i, 4, 8);
}
