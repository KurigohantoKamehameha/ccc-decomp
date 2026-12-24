#include "game/layout.h"
#include "game/name_entry.h"
#include "game/vec_copy.h"
#include "game/name_entry_funcs.h"

struct Label {
    int count;
    char value[12];
    char name[12];
    char text[12];
};

extern "C" const char *g_NameEntryFont02Part;
extern "C" float g_LayoutTextOffsetY;
extern "C" LayoutColor Layout_GetPartColorNamed(Layout *, const char *);
extern "C" void Layout_DrawText(Layout *, const Pos2 *, const Pos2 *, const char *, LayoutColor, int, unsigned int);

extern "C" int Layout_FindPart(Layout *layout, const char *name);
extern "C" void Layout_GetPartPos(Layout *layout, int part, Vec2 *pos);

void NameEntry_DrawName(NameEntry *menu)
{
    Label *label = ((Label *)&menu->params);
    LayoutColor color = Layout_GetPartColorNamed(&menu->layout, g_NameEntryFont02Part);
    const char *name = label->name;
    if (name) {
        Pos2 pos(0.0f, 0.0f);
        Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, g_NameEntryFont02Part), (Vec2 *)&pos);
        pos.y += g_LayoutTextOffsetY;
        Pos2 size(18.0f, 18.0f);
        Layout_DrawText(&menu->layout, &pos, &size, name, color, 0, 3);
    }
    const char *value = label->value;
    if (value) {
        Pos2 pos(0.0f, 0.0f);
        Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, g_NameEntryFont02Part), (Vec2 *)&pos);
        pos.x += 80.0f;
        pos.y += g_LayoutTextOffsetY;
        Pos2 size(18.0f, 18.0f);
        Layout_DrawText(&menu->layout, &pos, &size, value, color, 0, 3);
    }
}
