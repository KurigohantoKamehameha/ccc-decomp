#include "game/layout.h"

typedef struct { int x,y; char pad[0x15]; unsigned char active; } Data;
typedef struct { char pad00[0x50]; Layout layout; char padB0[0x50]; char parser[0x14]; Data data; } State;
extern void Gallery_CallState(void *, State *);
extern void Layout_Update(Layout *);
extern void Layout_SetPartOffsetNamed(Layout *, int, float *);
extern void Gallery_Close(void);
extern int g_GallerySelectPart;
void Gallery_Update(State *s)
{
    float position[4];
    Layout *layout;
    Data *data;
    Gallery_CallState(s->parser, s);
    layout = &s->layout;
    Layout_Update(layout);
    data = &s->data;
    float x = (float)data->x;
    float y = (float)data->y;
    float px = x * 126.0f; float py = y * 74.0f;
    position[0] = px;
    position[1] = py;

    Layout_SetPartOffsetNamed(layout, g_GallerySelectPart, position);
    if (data->active == 1)
        Gallery_Close();
}
