#include "game/bpt.h"

extern "C" {
extern void Task_SetEnabled(Bpt *, int);

void Bpt_Update(Bpt *fade)
{
    switch (fade->state) {
    case 0: {
        int frame = ++fade->fadeFrame;
        int opacity = frame * 255 / 6;
        fade->alpha = opacity;
        if (frame >= 6) {
            fade->state = 1;
        }
        break;
    }
    case 1:
        break;
    case 2: {
        int frame = --fade->fadeFrame;
        int opacity = frame * 255 / 6;
        fade->alpha = opacity;
        if (frame <= 0) {
            Task_SetEnabled(fade, 0);
        }
        break;
    }
    }
}
}
