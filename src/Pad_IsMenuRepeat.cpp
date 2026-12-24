#include "game/pad_repeat.h"

extern "C" unsigned char Pad_IsRepeat(PadRepeat *, int, int, unsigned int);

extern "C" unsigned char Pad_IsMenuRepeat(PadRepeat *padRepeat, int i)
{
    return Pad_IsRepeat(padRepeat, i, 4, 8);
}
