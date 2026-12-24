#include "game/layout.h"
#include "game/popup_dialog.h"
#include "game/vec_copy.h"
#include "game/popup_dialog_funcs.h"
#include "game/selection_parts.h"

typedef union Color {
    unsigned int word;
    unsigned char rgba[4];
} Color;

extern "C" Pos2 *Vfpu_Vec2Add(Pos2 *, const Pos2 *, const Pos2 *);

inline Pos2 operator+(const Pos2 &a, const Pos2 &b)
{
    Pos2 r;
    Vfpu_Vec2Add(&r, &a, &b);
    return r;
}

inline Pos2 &operator+=(Pos2 &pos, const Pos2 &offset)
{
    pos = pos + offset;
    return pos;
}

extern "C" const char *g_PopupDialogSharCsr00Part;
extern "C" const char s_shar_32x32_02_2[1];
extern "C" void Layout_SetPartOffsetNamed(Layout *, const char *, Pos2 *);
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" void Layout_SetPriority(Layout *, int);
extern "C" void Layout_SetLayer(Layout *, int);

inline Color GetPartColor(Layout *layout, const char *part)
{
    return Layout_GetPartColorNamed(layout, part);
}

extern "C" int Layout_FindPart(Layout *layout, const char *name);
extern "C" void Layout_GetPartPos(Layout *layout, int part, Vec2 *pos);

void PopupDialog_PositionIcons(PopupDialog *panel)
{
    if (panel->mode == 3 || panel->mode == 4 || panel->mode == 5 || panel->mode == 6) {
        Pos2 pos(0.0f, 0.0f);
        Layout_GetPartPos(
            &panel->layout, Layout_FindPart(&panel->layout, (int)(g_PopupDialogSharCsr00Part)), (Vec2 *)&pos);
        Pos2 shift(0.0f, 0.0f);
        if (panel->choice == 1)
            shift.y = 20.0f;
        Layout_SetPartOffsetNamed(&panel->layout, s_shar_32x32_02_2, &shift);
        GetPartColor(&panel->layout, g_PopupDialogSharCsr00Part);
        Layout_SetPriority(&panel->indicator, 14);
        Layout_SetLayer(&panel->indicator, panel->layer);
        pos += shift;
        pos += (*(Pos2 *)&panel->offset);
        *(Pos2 *)&panel->indicator.pos = pos;
    }
}
