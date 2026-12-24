#include "game/funcs.h"
#include "game/layout.h"
typedef union { unsigned int word; unsigned char rgba[4]; } Color;

struct Point { float x; float y; Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
struct Label { int count; char value[12]; char name[12]; char text[12]; };
struct Menu { char pad[0x60]; Layout layout; char pad2[0x1FC]; Label label; };
extern "C" const char *g_NameEntryFont02Part;
extern "C" float g_LayoutTextOffsetY;
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" void Layout_DrawText(Layout *, const Point *, const Point *, const char *, Color, int, unsigned int);
extern "C" void NameEntry_DrawName(Menu *menu)
{
    Label *label = &menu->label;
    Color color = Layout_GetPartColorNamed(&menu->layout, g_NameEntryFont02Part);
    const char *name = label->name;
    if (name) {
        Point pos(0.0f, 0.0f);
        Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, (int)(g_NameEntryFont02Part)), &pos);
        pos.y += g_LayoutTextOffsetY;
        Point size(18.0f, 18.0f);
        Layout_DrawText(&menu->layout, &pos, &size, name, color, 0, 3);
    }
    const char *value = label->value;
    if (value) {
        Point pos(0.0f, 0.0f);
        Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, (int)(g_NameEntryFont02Part)), &pos);
        pos.x += 80.0f;
        pos.y += g_LayoutTextOffsetY;
        Point size(18.0f, 18.0f);
        Layout_DrawText(&menu->layout, &pos, &size, value, color, 0, 3);
    }
}
