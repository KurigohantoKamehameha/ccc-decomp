#include "game/bpt.h"

extern void Task_SetEnabled(Bpt *, int);

void Bpt_Update(Bpt *fade)
{
    switch (fade->f48) {
    case 0: {
        int frame = ++fade->f54;
        int opacity = frame * 255 / 6;
        fade->f50 = opacity;
        if (frame >= 6) {
            fade->f48 = 1;
        }
        break;
    }
    case 1:
        break;
    case 2: {
        int frame = --fade->f54;
        int opacity = frame * 255 / 6;
        fade->f50 = opacity;
        if (frame <= 0) {
            Task_SetEnabled(fade, 0);
        }
        break;
    }
    }
}
