#include "game/menu_input_funcs.h"
#include "game/pad.h"
#include "game/pad_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#ifdef CCC_PORT
#include "menu_pointer.h"
#endif

static inline unsigned char IsPressed(Pad *pad, int i)
{
    return pad->btn[i].pressed == 0;
}

int MenuInput_SelectLeftRight(int *value, int max, int min, bool wrap, bool sound)
{
    int moved = 0;
    int old = *value;
    Pad *pad = &g_Pad;
    if (IsPressed(pad, PAD_LEFT) == 1) {
        *value = old - 1;
        if (*value < min)
            *value = wrap ? max : min;
        moved = 3;
        if (sound && old != *value)
            Se_Play(SE_CURSOR);
    } else if (IsPressed(pad, PAD_RIGHT) == 1) {
        *value = old + 1;
        if (max < *value)
            *value = wrap ? min : max;
        moved = 4;
        if (sound && old != *value)
            Se_Play(SE_CURSOR);
    }
    return moved;
}

int MenuInput_SelectLeftRightShoulder(int *value, int max, int min, bool wrap, bool sound)
{
    int moved = 0;
    int old = *value;
    Pad *pad = &g_Pad;
    if (IsPressed(pad, PAD_LEFT) == 1 || IsPressed(pad, PAD_L) == 1) {
        *value = old - 1;
        if (*value < min)
            *value = wrap ? max : min;
        moved = 3;
        if (sound && old != *value)
            Se_Play(SE_CURSOR);
    } else if (IsPressed(pad, PAD_RIGHT) == 1 || IsPressed(pad, PAD_R) == 1) {
        *value = old + 1;
        if (max < *value)
            *value = wrap ? min : max;
        moved = 4;
        if (sound && old != *value)
            Se_Play(SE_CURSOR);
    }
    return moved;
}

int MenuInput_SelectUpDown(int *value, int max, int min, bool wrap)
{
    int moved = 0;
    if (max <= 0)
        return moved;
#ifdef CCC_PORT
    MenuPointer_ReportList(value, *value, max + 1, *value, max + 1);
#endif
    int old = *value;
    Pad *pad = &g_Pad;
    unsigned char next = IsPressed(pad, PAD_DOWN);
    unsigned char nextRepeat = Pad_IsMenuRepeat((PadRepeat *)pad, PAD_DOWN);
    unsigned char prev = IsPressed(pad, PAD_UP);
    unsigned char prevRepeat = Pad_IsMenuRepeat((PadRepeat *)pad, PAD_UP);
    if (next | nextRepeat) {
        if (++*value >= max + 1)
            *value = next ? (wrap ? min : max) : max;
        moved = 2;
        if (old != *value)
            Se_Play(SE_CURSOR);
    } else if (prev | prevRepeat) {
        if (--*value < 0)
            *value = prev ? (wrap ? max : min) : min;
        moved = 1;
        if (old != *value)
            Se_Play(SE_CURSOR);
    }
    return moved;
}

int MenuInput_SelectLeftRightRepeat(int *value, int max, int min, bool sound)
{
    int moved = 0;
    Pad *pad = &g_Pad;
    unsigned char right = IsPressed(pad, PAD_RIGHT);
    unsigned char rightRepeat = Pad_IsMenuRepeat((PadRepeat *)pad, PAD_RIGHT);
    unsigned char left = IsPressed(pad, PAD_LEFT);
    unsigned char leftRepeat = Pad_IsMenuRepeat((PadRepeat *)pad, PAD_LEFT);
    if (right | rightRepeat) {
        int old = *value;
        if (++*value >= max + 1)
            *value = right ? min : max;
        moved = 4;
        if (old != *value && sound == 1)
            Se_Play(SE_CURSOR);
    } else if (left | leftRepeat) {
        int old = *value;
        if (--*value < 0)
            *value = left ? max : min;
        moved = 3;
        if (old != *value && sound == 1)
            Se_Play(SE_CURSOR);
    }
    return moved;
}

int MenuInput_SelectUpDownWrap(Selection *position, int max, int min)
{
    int result = 0;
#ifdef CCC_PORT
    MenuPointer_ReportList(position, *(int *)position, max + 1, *(int *)position, max + 1);
#endif
    int old = *((int *)position);
    int next = Pad_IsMenuRepeat((PadRepeat *)&g_Pad, PAD_DOWN);
    int prev = Pad_IsMenuRepeat((PadRepeat *)&g_Pad, PAD_UP);
    if (next) {
        ++*((int *)position);
        if (*((int *)position) > max)
            *((int *)position) = min;
        result = 2;
        if (*(volatile int *)(position) != old)
            Se_Play(SE_CURSOR);
    } else if (prev) {
        --*((int *)position);
        if (*((int *)position) < 0)
            *((int *)position) = max;
        result = 1;
        if (*(volatile int *)(position) != old)
            Se_Play(SE_CURSOR);
    }
    return result;
}

int MenuInput_ScrollList(int *top, int *cursor, int count, int rows)
{
    int result = 0;
    if (count <= 0 || rows <= 0)
        return result;
#ifdef CCC_PORT
    MenuPointer_ReportList(cursor, *top + *cursor, count, *cursor, rows);
#endif
    Pad *pad = &g_Pad;
    unsigned char up = IsPressed(pad, PAD_UP);
    unsigned char upRepeat = Pad_IsFastRepeat((PadRepeat *)pad, PAD_UP);
    unsigned char down = IsPressed(pad, PAD_DOWN);
    unsigned char downRepeat = Pad_IsFastRepeat((PadRepeat *)pad, PAD_DOWN);
    if (up | upRepeat) {
        int old = *cursor;
        if (--*cursor < 0) {
            if (*cursor <= 0 && --*top < 0)
                *top = 0;
            *cursor = 0;
            if (!*cursor && !*top && up) {
                *top = count - rows;
                *cursor = rows - 1;
            }
        }
        result = 1;
        if (old != *cursor)
            Se_Play(SE_CURSOR);
    } else if (down | downRepeat) {
        int old = *cursor;
        if (++*cursor >= rows) {
            count -= rows;
            if (*cursor == rows && ++*top >= count)
                *top = count;
            *cursor = rows - 1;
            int row = 0;
            int end = *cursor;
            if (end >= 0)
                row = end;
            *cursor = row;
            if (*top == count && *cursor == rows - 1 && down) {
                *top = 0;
                *cursor = 0;
            }
        }
        result = 2;
        if (old != *cursor)
            Se_Play(SE_CURSOR);
    }
    return result;
}

bool MenuInput_IsCirclePressed(int se)
{
    if ((((unsigned int)g_Pad.btn[PAD_CIRCLE].pressed < 1) & 0xFF) == 0) {
        return 0;
    }
    Se_Play(se);
    return 1;
}

bool MenuInput_IsCrossPressed(bool playSe)
{
    int pressed = (g_Pad.btn[PAD_CROSS].pressed == PAD_PRESSED) & 0xFF;
    if (pressed) {
        if (playSe)
            Se_Play(SE_CANCEL);
        return 1;
    }
    return 0;
}

bool MenuInput_IsTrianglePressed(bool playSe)
{
    int pressed = (g_Pad.btn[PAD_TRIANGLE].pressed == PAD_PRESSED) & 0xFF;
    if (pressed) {
        if (playSe)
            Se_Play(6);
        return 1;
    }
    return 0;
}

bool MenuInput_IsSquarePressed(bool playSe)
{
    int pressed = (g_Pad.btn[PAD_SQUARE].pressed == PAD_PRESSED) & 0xFF;
    if (pressed) {
        if (playSe)
            Se_Play(6);
        return 1;
    }
    return 0;
}

bool MenuInput_IsSelectPressed(bool playSe)
{
    int pressed = (g_Pad.btn[PAD_SELECT].pressed == PAD_PRESSED) & 0xFF;
    if (pressed) {
        if (playSe)
            Se_Play(6);
        return 1;
    }
    return 0;
}

bool MenuInput_IsUpPressed(bool playSe)
{
    bool pressed = g_Pad.btn[PAD_UP].pressed == PAD_PRESSED;
    if (pressed && playSe) {
        Se_Play(SE_CURSOR);
    }
    return pressed;
}

bool MenuInput_IsDownPressed(bool playSe)
{
    bool pressed = g_Pad.btn[PAD_DOWN].pressed == PAD_PRESSED;
    if (pressed && playSe) {
        Se_Play(SE_CURSOR);
    }
    return pressed;
}

bool MenuInput_IsLeftPressed(bool playSe)
{
    bool pressed = g_Pad.btn[PAD_LEFT].pressed == PAD_PRESSED;
    if (pressed && playSe) {
        Se_Play(SE_CURSOR);
    }
    return pressed;
}

bool MenuInput_IsRightPressed(bool playSe)
{
    bool pressed = g_Pad.btn[PAD_RIGHT].pressed == PAD_PRESSED;
    if (pressed && playSe) {
        Se_Play(SE_CURSOR);
    }
    return pressed;
}

bool MenuInput_IsLPressed(bool playSe)
{
    bool pressed = g_Pad.btn[PAD_L].pressed == PAD_PRESSED;
    if (pressed && playSe) {
        Se_Play(6);
    }
    return pressed;
}

bool MenuInput_IsRPressed(bool playSe)
{
    bool pressed = g_Pad.btn[PAD_R].pressed == PAD_PRESSED;
    if (pressed && playSe) {
        Se_Play(6);
    }
    return pressed;
}

bool MenuInput_IsUpRepeat(bool playSe)
{
    bool isHeld =
        ((unsigned char)(g_Pad.btn[PAD_UP].pressed == 0) || Pad_IsFastRepeat((PadRepeat *)((Pad *)&g_Pad), PAD_UP) != 0)
            ? 1
            : 0;
    if (isHeld && playSe)
        Se_Play(SE_CURSOR);
    return isHeld;
}

bool MenuInput_IsDownRepeat(bool playSe)
{
    bool r = ((unsigned char)(g_Pad.btn[PAD_DOWN].pressed == 0) ||
                 Pad_IsFastRepeat((PadRepeat *)((Pad *)&g_Pad), PAD_DOWN) != 0)
                 ? 1
                 : 0;
    if (r && playSe)
        Se_Play(SE_CURSOR);
    return r;
}

bool MenuInput_IsLeftRepeat(bool playSe)
{
    bool r = ((unsigned char)(g_Pad.btn[PAD_LEFT].pressed == 0) ||
                 Pad_IsFastRepeat((PadRepeat *)((Pad *)&g_Pad), PAD_LEFT) != 0)
                 ? 1
                 : 0;
    if (r && playSe)
        Se_Play(SE_CURSOR);
    return r;
}

bool MenuInput_IsRightRepeat(bool playSe)
{
    bool r = ((unsigned char)(g_Pad.btn[PAD_RIGHT].pressed == 0) ||
                 Pad_IsFastRepeat((PadRepeat *)((Pad *)&g_Pad), PAD_RIGHT) != 0)
                 ? 1
                 : 0;
    if (r && playSe)
        Se_Play(SE_CURSOR);
    return r;
}

bool MenuInput_IsLHeld(void)
{
    bool held = g_Pad.btn[PAD_L].pressed == PAD_PRESSED || g_Pad.btn[PAD_L].pressed == PAD_HELD;
    return held;
}

bool MenuInput_IsRHeld(void)
{
    bool held = g_Pad.btn[PAD_R].pressed == PAD_PRESSED || g_Pad.btn[PAD_R].pressed == PAD_HELD;
    return held;
}

bool MenuInput_IsLeftRightPressed(bool playSe)
{
    if (MenuInput_IsLeftPressed(playSe) == 1)
        return true;
    return MenuInput_IsRightPressed(playSe);
}

bool MenuInput_IsLeftRightShoulderPressed(bool playSe)
{
    if (MenuInput_IsLeftRightPressed(playSe) == 1)
        return true;
    if (MenuInput_IsLPressed(playSe) == 1)
        return true;
    return MenuInput_IsRPressed(playSe) == 1;
}

bool MenuInput_IsUpDownPressed(void)
{
    bool r = true;
    if (MenuInput_IsUpPressed(1) == 1) {
        return r;
    }
    return MenuInput_IsDownPressed(1);
}
