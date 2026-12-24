#include "game/pad_repeat.h"
#include "game/pad_funcs.h"

unsigned char Pad_IsMenuRepeat(PadRepeat *padRepeat, int i)
{
    return Pad_IsRepeat(padRepeat, i, 4, 8);
}
