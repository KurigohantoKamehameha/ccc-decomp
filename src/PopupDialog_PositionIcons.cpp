#include "game/funcs.h"
#include "game/layout.h"
#include "game/popup_dialog.h"
typedef union { unsigned int word; unsigned char rgba[4]; } Color;
struct Point { float x; float y; Point() {} Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
extern "C" Point *func_089986A8(Point *, const Point *, const Point *);
inline Point operator+(const Point &a, const Point &b)
{
    Point r;
    func_089986A8(&r, &a, &b);
    return r;
}
inline Point &operator+=(Point &pos, const Point &offset)
{
    pos = pos + offset;
    return pos;
}



extern "C" const char *g_PopupDialogSharCsr00Part;
extern "C" const char s_shar_32x32_02_2[1];
extern "C" void Layout_SetPartOffsetNamed(Layout *, const char *, Point *);
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" void Layout_SetPriority(Layout *, int);
extern "C" void Layout_SetLayer(Layout *, int);

inline Color GetPartColor(Layout *layout, const char *part)
{
    return Layout_GetPartColorNamed(layout, part);
}

extern "C" void PopupDialog_PositionIcons(PopupDialog *panel)
{
    if (panel->mode == 3 || panel->mode == 4 || panel->mode == 5 || panel->mode == 6) {
        Point pos(0.0f, 0.0f);
        Layout_GetPartPos(&panel->layout, Layout_FindPart(&panel->layout, (int)(g_PopupDialogSharCsr00Part)), &pos);
        Point shift(0.0f, 0.0f);
        if (panel->choice == 1) shift.y = 20.0f;
        Layout_SetPartOffsetNamed(&panel->layout, s_shar_32x32_02_2, &shift);
        GetPartColor(&panel->layout, g_PopupDialogSharCsr00Part);
        Layout_SetPriority(&panel->indicator, 14);
        Layout_SetLayer(&panel->indicator, panel->layer);
        pos += shift;
        pos += (*(Point *)&panel->offset);
        *(Point *)&panel->indicator.pos = pos;
    }
}
