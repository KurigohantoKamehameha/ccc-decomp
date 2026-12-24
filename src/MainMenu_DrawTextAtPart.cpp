#include "game/layout.h"
#include "game/main_menu.h"
#include "game/vec_copy.h"
#include "game/main_menu_funcs.h"
#include "game/chunk_funcs.h"
#include "game/text_funcs.h"
#include "game/layout_globals.h"
#include "game/main_menu_globals.h"
#include "game/text_globals.h"

extern "C" LayoutColor Layout_GetPartColorNamed(Layout *, const char *);
extern "C" int Layout_GetPartPriorityNamed(Layout *, const char *);
extern "C" void Layout_DrawText(Layout *, const Pos2 *, const Size2 *, const char *, LayoutColor, int, unsigned int);

extern "C" int Layout_FindPart(Layout *layout, const char *name);
extern "C" void Layout_GetPartPos(Layout *layout, int part, Vec2 *pos);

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
    Layout_GetPartPos(layout, Layout_FindPart(layout, part), (Vec2 *)&pos);
    pos.x = pos.x - width + (*(Size2 *)&g_LayoutTextScale).w;
    pos.y = pos.y - (*(Size2 *)&g_LayoutTextScale).h * 0.5f + (*(Size2 *)&g_LayoutTextScale).h;
    LayoutColor color = Layout_GetPartColorNamed(layout, part);
    color.rgba[0] = 0xF0;
    color.rgba[1] = 0xF0;
    color.rgba[2] = 0xF0;
    if (!lit) {
        color.rgba[3] = color.rgba[3] >> 1;
    }
    int depth = Layout_GetPartPriorityNamed(layout, g_MainMenuMainTrigger00Part) + 1;
    Layout_DrawText(layout, &pos, ((Size2 *)&g_LayoutTextScale), text, color, 0, depth + 1);
}
