#include "game/layout.h"

typedef union { unsigned int word; unsigned char rgba[4]; } Color;
struct Point { float x; float y; Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
extern "C" void Layout_SetPartColor(Layout *, int, Color);

struct Menu {
    char pad[0x50];
    Layout icons;
    char widget[0x30];
    char list[0x160];
    Layout first;
    Layout second;
    char gap300[0x9B0];
    char sequence[0x14];
    struct Control { char pad[0x59]; unsigned char active; } control;
    char gapD1E[0x12];
    char label[0x90];
    const char *part;

    void tint(Color color) {
        for (int i = 0; i < icons.partCount; ++i)
            Layout_SetPartColor(&icons, i, color);
    }
};

extern "C" const char *D_08A28F78;
extern "C" const char D_089BA390[1], D_089BA398[1], D_089BA3A0[1], D_089BA3A8[1];
extern "C" void Shop_CallState(void *, Menu *);
extern "C" void FadeRect_Update(void *);
extern "C" void Layout_Update(Layout *);
extern "C" void PopupDialog_Update(void *);
extern "C" void ScrollBar_SetAlphaFromColor(void *, unsigned);
extern "C" void ScrollBar_SetPos(void *, const Point *);
extern "C" void ScrollBar_Update(void *);
extern "C" int Shop_IsState(void *, const char *);
extern "C" void Layout_SetAllPartOffsets(Layout *, const Point *);
extern "C" void MenuIndicator_Update(Layout *);
extern "C" void Shop_Close();
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" int Layout_FindPart(Layout *, const char *);
extern "C" void Layout_GetPartPos(Layout *, int, Point *);

extern "C" void Shop_Update(Menu *menu)
{
    Shop_CallState(menu->sequence, menu);
    FadeRect_Update(menu->widget);
    Layout_Update(&menu->first);
    Layout_Update(&menu->second);
    PopupDialog_Update(menu->list);
    Color label = Layout_GetPartColorNamed(&menu->second, D_08A28F78);
    ScrollBar_SetAlphaFromColor(menu->label, label.word);
    Point anchor(0.0f, 0.0f);
    Layout_GetPartPos(&menu->second, Layout_FindPart(&menu->second, D_08A28F78), &anchor);
    ScrollBar_SetPos(menu->label, &anchor);
    ScrollBar_Update(menu->label);

    Point pos(0.0f, 0.0f);
    Color color;
    color.word = 0;
    if (Shop_IsState(menu->sequence, D_089BA390) || Shop_IsState(menu->sequence, D_089BA398)) {
        Layout_GetPartPos(&menu->first, Layout_FindPart(&menu->first, menu->part), &pos);
        color = Layout_GetPartColorNamed(&menu->first, menu->part);
    } else if (Shop_IsState(menu->sequence, D_089BA3A0) || Shop_IsState(menu->sequence, D_089BA3A8)) {
        Layout_GetPartPos(&menu->second, Layout_FindPart(&menu->second, menu->part), &pos);
        pos.x -= 1.0f;
        color = Layout_GetPartColorNamed(&menu->second, menu->part);
    }
    Layout_SetAllPartOffsets(&menu->icons, &pos);
    MenuIndicator_Update(&menu->icons);
    menu->tint(color);
    Menu::Control *control = &menu->control;
    if (control->active == 1) Shop_Close();
}
