#include "game/funcs.h"
#include "game/layout.h"
typedef union { unsigned int word; unsigned char rgba[4]; } Color;

struct Point { float x; float y; Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
struct Label { char pad[0x1C]; char text[1]; };
struct Menu { char pad[0x60]; Layout layout; char pad2[0x1FC]; Label label; };
extern "C" const char *g_NameEntryFont03Part;
extern "C" float g_LayoutTextOffsetY;
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" void Layout_DrawText(Layout *, const Point *, const Point *, const char *, Color, int, unsigned int);
extern "C" void NameEntry_DrawNick(Menu *menu)
{
    Color color = Layout_GetPartColorNamed(&menu->layout, g_NameEntryFont03Part);
    Label *label = &menu->label;
    const char *text = label->text;
    if (text) {
        Point pos(0.0f, 0.0f);
        Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, (int)(g_NameEntryFont03Part)), &pos);
        pos.y += g_LayoutTextOffsetY;
        Point size(18.0f, 18.0f);
        Layout_DrawText(&menu->layout, &pos, &size, text, color, 0, 3);
    }
}
