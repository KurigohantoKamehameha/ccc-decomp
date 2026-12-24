#include "game/layout.h"
#include "game/gallery_screen.h"

extern "C" {
extern void Gallery_CallState(void *, GalleryScreen *);
extern void Layout_Update(Layout *);
extern void Layout_SetPartOffsetNamed(Layout *, int, float *);
extern void Gallery_Close(void);
extern int g_GallerySelectPart;

void Gallery_Update(GalleryScreen *screen)
{
    float position[4];
    Layout *layout;
    GalleryScreenParams *data;
    Gallery_CallState(((char *)&screen->state), screen);
    layout = &screen->layout;
    Layout_Update(layout);
    data = &screen->params;
    float x = (float)data->column;
    float y = (float)data->row;
    float px = x * 126.0f;
    float py = y * 74.0f;
    position[0] = px;
    position[1] = py;

    Layout_SetPartOffsetNamed(layout, g_GallerySelectPart, position);
    if (data->variant == 1)
        Gallery_Close();
}
}
