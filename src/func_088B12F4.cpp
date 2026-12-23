extern "C" {
#include "game/panel_surface.h"
typedef struct __attribute__((aligned(16))) {
    float x, y;
} Point;
struct Control {
    char data[0x40];
};
struct Panel {
    Surface labels[5];
    Surface icons[5];
    Surface marks[5];
    Surface bars[5];
    Surface arrows[2];
    Surface frame;
    Control first;
    Control second;
};
extern void func_08878D84(void *, Point *, Point *, int, int, int, float);
static inline void ShowSurface(Surface *surface, int layer)
{
    surface->enabled = 1;
    surface->layer = layer;
    int color = surface->color;
    int red = (color >> 16) & 255;
    int green = (color >> 8) & 255;
    surface->color = (red << 16) | (green << 8) | (color & 255);
}
void func_088B12F4(Panel *panel)
{
    for (int i = 0; i < 5; ++i) {
        Surface_SetResource(&panel->labels[i], 0x1360039);
        ShowSurface(&panel->labels[i], 13);
        Surface_SetResource(&panel->icons[i], 0x136000D + i);
        ShowSurface(&panel->icons[i], 13);
        Surface_SetResource(&panel->marks[i], 0x134004C);
        ShowSurface(&panel->marks[i], 14);
        Surface_SetResource(&panel->bars[i], 0x136003B);
        ShowSurface(&panel->bars[i], 13);
    }
    for (int i = 0; i < 2; ++i) {
        Surface_SetResource(&panel->arrows[i], 0x1340020);
        ShowSurface(&panel->arrows[i], 13);
    }
    Surface_SetResource(&panel->frame, 0x1340007);
    ShowSurface(&panel->frame, 13);
    Control *first = &panel->first;
    Point start, end;
    start.x = 86.0f;
    start.y = 5.0f;
    end.x = 0.0f;
    end.y = 0.0f;
    func_08878D84(first, &start, &end, 0x1360027, 1, 8, 1.0f);
    Control *second = &panel->second;
    end.x = 86.0f;
    end.y = 5.0f;
    start.x = 0.0f;
    start.y = 0.0f;
    func_08878D84(second, &end, &start, 0x136002E, 1, 8, 1.0f);
}
}
