#include "game/funcs.h"
#include "game/layout.h"
#include "game/main_menu.h"
#include "game/vec_copy.h"
#include "game/selection_parts.h"
#include "game/main_menu_funcs.h"

typedef union Color
{
    unsigned int word;
    unsigned char rgba[4];
} Color;

extern "C" Size2 g_LayoutTextScale;
extern "C" float g_DefaultTextSize;
extern "C" const char *g_MainMenuMainTrigger00Part;
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" int Layout_GetPartPriorityNamed(Layout *, const char *);
extern "C" void Layout_DrawText(Layout *, const Pos2 *, const Size2 *, const char *, Color, int, unsigned int);

void MainMenu_DrawTextAtPart(MainMenu *hud, int id, int fallback, const char *part)
{
    bool lit = true;
    Layout *layout = &hud->textLayout;
    int key = id;
    if (key < 0) {
        key = fallback;
        lit = false;
    }
    const char *text = (const char *)(Chunk_Find((int *)(((char *)&hud->text)), key));
    float width = Text_Measure((char *)(text), (int)g_DefaultTextSize, 0);
    Pos2 pos(0.0f, 0.0f);
    Layout_GetPartPos(layout, Layout_FindPart(layout, (int)(part)), &pos);
    pos.x = pos.x - width + g_LayoutTextScale.w;
    pos.y = pos.y - g_LayoutTextScale.h * 0.5f + g_LayoutTextScale.h;
    Color color = Layout_GetPartColorNamed(layout, part);
    color.rgba[0] = 0xF0;
    color.rgba[1] = 0xF0;
    color.rgba[2] = 0xF0;
    if (!lit) {
        color.rgba[3] = color.rgba[3] >> 1;
    }
    int depth = Layout_GetPartPriorityNamed(layout, g_MainMenuMainTrigger00Part) + 1;
    Layout_DrawText(layout, &pos, &g_LayoutTextScale, text, color, 0, depth + 1);
}
