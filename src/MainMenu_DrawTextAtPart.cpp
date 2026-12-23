#include "game/funcs.h"
#include "game/layout.h"
typedef union { unsigned int word; unsigned char rgba[4]; } Color;

struct Point { float x; float y; Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
struct Size { float w; float h; };
struct Hud { char pad[0x180]; Layout layout; char pad2[0x2A0]; char chunk[1]; };
extern "C" Size D_08B64F60;
extern "C" float D_089BB8B0;
extern "C" const char *D_08A28B90;
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" int Layout_GetPartPriorityNamed(Layout *, const char *);
extern "C" void Layout_DrawText(Layout *, const Point *, const Size *, const char *, Color, int, unsigned int);
extern "C" void MainMenu_DrawTextAtPart(Hud *hud, int id, int fallback, const char *part)
{
    bool lit = true;
    Layout *layout = &hud->layout;
    int key = id;
    if (key < 0) {
        key = fallback;
        lit = false;
    }
    const char *text = (const char *)(Chunk_Find((int *)(hud->chunk), key));
    float width = Text_Measure((char *)(text), (int)D_089BB8B0, 0);
    Point pos(0.0f, 0.0f);
    Layout_GetPartPos(layout, Layout_FindPart(layout, (int)(part)), &pos);
    pos.x = pos.x - width + D_08B64F60.w;
    pos.y = pos.y - D_08B64F60.h * 0.5f + D_08B64F60.h;
    Color color = Layout_GetPartColorNamed(layout, part);
    color.rgba[0] = 0xF0;
    color.rgba[1] = 0xF0;
    color.rgba[2] = 0xF0;
    if (!lit) {
        color.rgba[3] = color.rgba[3] >> 1;
    }
    int depth = Layout_GetPartPriorityNamed(layout, D_08A28B90) + 1;
    Layout_DrawText(layout, &pos, &D_08B64F60, text, color, 0, depth + 1);
}
