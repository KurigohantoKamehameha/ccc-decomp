#include "game/funcs.h"
#include "game/layout.h"
#include "game/sg.h"
#include "game/vec_copy.h"
#include "game/selection_parts.h"

typedef union Color
{
    unsigned int word;
    unsigned char rgba[4];
} Color;

struct State {
    int step;
    int kind;
};

extern "C" char s_profile[1];
extern "C" char s_sg01_a[1];
extern "C" char s_sg02_a[1];
extern "C" char s_sg03_a[1];
extern "C" char s_sg04_a[1];
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" void Layout_SetPartAlpha(Layout *, int, Color);

extern "C" void Sg_PositionProfileIcons(Sg *panel)
{
    const char *part = 0;
    State *state = ((State *)&panel->params);
    switch (state->kind) {
    case 0:
        part = s_profile;
        break;
    case 1:
        part = s_sg01_a;
        break;
    case 2:
        part = s_sg02_a;
        break;
    case 3:
        part = s_sg03_a;
        break;
    case 4:
        part = s_sg04_a;
        break;
    }
    if (part) {
        Pos2 pos(0.0f, 0.0f);
        Layout_GetPartPos(&panel->profileLayout, Layout_FindPart(&panel->profileLayout, (int)(part)), &pos);
        Color color = Layout_GetPartColorNamed(&panel->profileLayout, part);
        int count = panel->profileBarLayout.partCount;
        for (int i = 0; i < count; i++) {
            Layout_SetPartAlpha(&panel->profileBarLayout, i, color);
        }
        *(Pos2 *)&panel->profileBarLayout.pos = pos;
    }
}
