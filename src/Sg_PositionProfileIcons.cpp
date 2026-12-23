#include "game/funcs.h"
#include "game/layout.h"
typedef union { unsigned int word; unsigned char rgba[4]; } Color;
struct Point { float x; float y; Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
struct State { int step; int kind; };
struct Panel { char pad[0x170]; Layout layout; Layout icons; char pad5[0x14]; State state; };
extern "C" char D_089B997C[1];
extern "C" char D_089B9984[1];
extern "C" char D_089B998C[1];
extern "C" char D_089B9994[1];
extern "C" char D_089B999C[1];
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" void Layout_SetPartAlpha(Layout *, int, Color);
extern "C" void Sg_PositionProfileIcons(Panel *panel)
{
    const char *part = 0;
    State *state = &panel->state;
    switch (state->kind) {
    case 0:
        part = D_089B997C;
        break;
    case 1:
        part = D_089B9984;
        break;
    case 2:
        part = D_089B998C;
        break;
    case 3:
        part = D_089B9994;
        break;
    case 4:
        part = D_089B999C;
        break;
    }
    if (part) {
        Point pos(0.0f, 0.0f);
        Layout_GetPartPos(&panel->layout, Layout_FindPart(&panel->layout, (int)(part)), &pos);
        Color color = Layout_GetPartColorNamed(&panel->layout, part);
        int count = panel->icons.partCount;
        for (int i = 0; i < count; i++) {
            Layout_SetPartAlpha(&panel->icons, i, color);
        }
        *(Point *)&panel->icons.pos = pos;
    }
}
