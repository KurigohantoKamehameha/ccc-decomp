#include "game/layout.h"
#include "game/name_entry.h"
#include "game/vec_copy.h"
#include "game/name_entry_funcs.h"

struct Label {
    char pad[0x1C];
    char text[1];
};

extern "C" const char *g_NameEntryFont03Part;
extern "C" float g_LayoutTextOffsetY;
extern "C" LayoutColor Layout_GetPartColorNamed(Layout *, const char *);
extern "C" void Layout_DrawText(Layout *, const Pos2 *, const Pos2 *, const char *, LayoutColor, int, unsigned int);

extern "C" int Layout_FindPart(Layout *layout, const char *name);
extern "C" void Layout_GetPartPos(Layout *layout, int part, Vec2 *pos);

void NameEntry_DrawNick(NameEntry *menu)
{
    LayoutColor color = Layout_GetPartColorNamed(&menu->layout, g_NameEntryFont03Part);
    Label *label = ((Label *)&menu->params);
    const char *text = label->text;
    if (text) {
        Pos2 pos(0.0f, 0.0f);
        Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, g_NameEntryFont03Part), (Vec2 *)&pos);
        pos.y += g_LayoutTextOffsetY;
        Pos2 size(18.0f, 18.0f);
        Layout_DrawText(&menu->layout, &pos, &size, text, color, 0, 3);
    }
}
