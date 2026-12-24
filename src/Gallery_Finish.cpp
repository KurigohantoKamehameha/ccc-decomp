#include "game/gallery_screen.h"
#include "game/gallery_funcs.h"

extern "C" {
struct P {
    int a[7];
    unsigned char c;
    unsigned char on;
};

void Gallery_Finish(GalleryScreen *screen)
{
    struct P p;
    p.a[0] = screen->params.column;
    p.a[1] = screen->params.row;
    p.a[2] = screen->params.image;
    p.a[3] = screen->params.motion;
    p.a[4] = screen->params.option;
    p.a[5] = screen->params.index;
    p.a[6] = screen->params.voice;
    p.c = screen->params.active;
    p.on = 1;
    Gallery_SetParam((ScreenState *)&screen->state, (const GalleryScreenParams *)&p);
}
}
