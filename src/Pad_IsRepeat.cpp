#include "game/pad_repeat.h"

extern "C" unsigned char Pad_IsRepeat(PadRepeat *p, int i, int mod, unsigned int th)
{
    int r;
    int d;
    if (p->buttons[i].time == 1)
        return 1;
    if (p->buttons[i].time < th)
        return 0;
    d = p->buttons[i].time - th;
    r = 0;
    if (d == 0 || d % mod == 0)
        r = 1;
    return r;
}
