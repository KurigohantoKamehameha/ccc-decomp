#include "game/funcs.h"
#include "game/layout.h"
typedef union { unsigned int word; unsigned char rgba[4]; } Color;
struct Point { float x; float y; Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
extern "C" void Layout_SetPartAlpha(Layout *, int, Color);
struct Panel {
    char pad[0x50];
    Layout layout;
    Layout icons;
    char widget[0x3C];
    char sequence[0x14];
    int row;
    char gap5[12];
    char list[0x130];
    int mode;
    char gap6[0x14];
    unsigned char active;

    void positionAndTint(Color color, Point &point, float y) {
        int i = 0;
        int count = icons.partCount;
        point.y = y;
        if (i < count) do {
            Layout_SetPartAlpha(&icons, i, color);
            ++i;
        } while (i < icons.partCount);
    }
};
extern "C" char s_shar_32x32_00_5[1];
extern "C" const char *g_MenuCursorPart;
extern "C" void SaveMenu_CallState(void *, Panel *);
extern "C" void FadeRect_Update(void *);
extern "C" void Layout_Update(Layout *);
extern "C" void PopupDialog_Update(void *);
extern "C" void MenuIndicator_Update(Layout *);
extern "C" void SaveMenu_Close();
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" void Menu_UpdateRowIcons(Panel *panel)
{
    SaveMenu_CallState(panel->sequence, panel);
    if (panel->mode == 4)
        FadeRect_Update(panel->widget);
    Layout_Update(&panel->layout);
    PopupDialog_Update(panel->list);
    MenuIndicator_Update(&panel->icons);
    int *row = &panel->row;
    Color color = Layout_GetPartColorNamed(&panel->layout, s_shar_32x32_00_5);
    Point pos(0.0f, 0.0f);
    Layout_GetPartPos(&panel->layout, Layout_FindPart(&panel->layout, (int)(g_MenuCursorPart)), &pos);
    float y = pos.y + *row * 21.0f;
    panel->positionAndTint(color, pos, y);
    *(Point *)&panel->icons.pos = pos;
    if (panel->active == 1)
        SaveMenu_Close();
}
