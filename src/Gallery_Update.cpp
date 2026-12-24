#include "game/layout.h"
#include "game/gallery_screen.h"
#include "game/gallery_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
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

    Layout_SetPartOffsetNamed(layout, (const char *)g_GallerySelectPart, (const Vec2 *)position);
    if (data->variant == 1)
        Gallery_Close();
}
}
