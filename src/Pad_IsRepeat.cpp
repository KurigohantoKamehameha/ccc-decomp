#include "game/pad_repeat.h"
#include "game/pad_funcs.h"

unsigned char Pad_IsRepeat(PadRepeat *padRepeat, int i, int mod, unsigned int th)
{
    int r;
    int d;
    if (padRepeat->buttons[i].time == 1)
        return 1;
    if (padRepeat->buttons[i].time < th)
        return 0;
    d = padRepeat->buttons[i].time - th;
    r = 0;
    if (d == 0 || d % mod == 0)
        r = 1;
    return r;
}
