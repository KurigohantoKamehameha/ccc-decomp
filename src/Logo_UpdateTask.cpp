extern "C" {

#include "game/surface_setup.h"

struct Timing {
    int wait;
    int hold;
};

struct Slideshow {
    char pad00[0x50];
    Surface image;
    int step;
    unsigned int flags;
    int timer;
    int frame, duration;
    int start, end;
    int index;

    bool FadeDone() const { return frame == duration; }
};

extern const Timing g_LogoFrames[5];
extern const int g_LogoImages[5];
extern void Logo_StartFade(Slideshow *, int, int, int);
extern int Logo_IsSkipPressed(void);

void Logo_UpdateTask(Slideshow *show)
{
    switch (show->step) {
    case 0:
        show->step = 10;
        break;
    case 10:
        Logo_StartFade(show, 0, 255, 15);
        ++show->step;
        break;
    case 11:
        if (show->FadeDone()) {
            show->timer = 0;
            ++show->step;
        }
        break;
    case 12: {
        const Timing &timing = g_LogoFrames[show->index];
        int wait = timing.wait;
        int hold = timing.hold;
        if (++show->timer == (int)((unsigned int)wait + hold))
            ++show->step;
        break;
    }
    case 13:
        Logo_StartFade(show, 255, 0, 15);
        ++show->step;
        break;
    case 14:
        if (show->FadeDone()) {
            if (++show->index == 5) {
                show->step = 20;
            } else {
                Surface_SetResource(&show->image, g_LogoImages[show->index]);
                show->step = 10;
            }
        }
        break;
    case 20:
        show->flags |= 1;
        break;
    }
    if (show->frame < show->duration) {
        float progress = (float)++show->frame / show->duration;
        float alpha = (int)(show->start + (show->end - show->start) * progress);
        int color = show->image.color;
        int opacity = (int)((unsigned int)(int)alpha << 24) >> 24;
        show->image.color = (((unsigned int)opacity & 255) << 24) | (((color >> 16) & 255) << 16) |
                            (((color >> 8) & 255) << 8) | (color & 255);
    }
    if (show->step == 12) {
        int wait = g_LogoFrames[show->index].wait;
        if ((!wait || show->timer >= wait) && Logo_IsSkipPressed())
            show->step = 13;
    }
}
}
