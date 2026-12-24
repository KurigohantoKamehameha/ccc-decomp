#include "game/funcs.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/string_list_funcs.h"
#include "game/selection_parts.h"
struct NameEntry;

typedef union Color
{
    unsigned int word;
    unsigned char rgba[4];
} Color;

struct Label {
    int count;
    char pad[0x18];
    char text[1];
};

struct Menu {
    char pad[0x60];
    Layout layout;
    char pad2[0x1E4];
    void *strings;
    char pad3[0x2BC - 0x2A8];
    Label label;

    const char *text(int id) { return StringList_Find(strings, id); }
};

extern "C" const char *g_NameEntryFont01Part;
extern "C" float g_LayoutTextOffsetY;
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" void Layout_DrawText(Layout *, const Pos2 *, const Pos2 *, const char *, Color, int, unsigned int);

extern "C" void NameEntry_DrawGender(NameEntry *menu)
{
    Color color = Layout_GetPartColorNamed(&((Menu *)menu)->layout, g_NameEntryFont01Part);
    Pos2 pos(0.0f, 0.0f);
    Layout_GetPartPos(&((Menu *)menu)->layout, Layout_FindPart(&((Menu *)menu)->layout, (int)(g_NameEntryFont01Part)), &pos);
    pos.y += g_LayoutTextOffsetY;
    Pos2 size(19.0f, 19.0f);
    Label *label = &((Menu *)menu)->label;
    const char *text = ((Menu *)menu)->text(label->count == 0 ? -10 : -11);
    if (text) {
        Layout_DrawText(&((Menu *)menu)->layout, &pos, &size, text, color, 0, 3);
    }
}
