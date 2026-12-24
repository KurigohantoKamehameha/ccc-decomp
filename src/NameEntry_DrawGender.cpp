#include "game/funcs.h"
#include "game/layout.h"
typedef union { unsigned int word; unsigned char rgba[4]; } Color;
extern "C" const char *StringList_Find(void *, int);

struct Point { float x; float y; Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
struct Label { int count; char pad[0x18]; char text[1]; };
struct Menu { char pad[0x60]; Layout layout; char pad2[0x1E4]; void *strings; char pad3[0x2BC - 0x2A8]; Label label; const char *text(int id) { return StringList_Find(strings, id); } };
extern "C" const char *g_NameEntryFont01Part;
extern "C" float g_LayoutTextOffsetY;
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" void Layout_DrawText(Layout *, const Point *, const Point *, const char *, Color, int, unsigned int);
extern "C" void NameEntry_DrawGender(Menu *menu)
{
    Color color = Layout_GetPartColorNamed(&menu->layout, g_NameEntryFont01Part);
    Point pos(0.0f, 0.0f);
    Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, (int)(g_NameEntryFont01Part)), &pos);
    pos.y += g_LayoutTextOffsetY;
    Point size(19.0f, 19.0f);
    Label *label = &menu->label;
    const char *text = menu->text(label->count == 0 ? -10 : -11);
    if (text) {
        Layout_DrawText(&menu->layout, &pos, &size, text, color, 0, 3);
    }
}
