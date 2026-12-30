#include "game/menu_input_funcs.h"
#include "game/pad.h"
#include "game/pad_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"

static inline unsigned char Released(Pad *pad, int i)
{
    return pad->btn[i].pressed == 0;
}

int MenuInput_SelectLeftRight(int *cur, int max, int min, bool wrap, bool sound)
{
    int r = 0;
    int old = *cur;
    Pad *pad = &g_Pad;
    if (Released(pad, 5) == 1) {
        *cur = old - 1;
        if (*cur < min)
            *cur = wrap ? max : min;
        r = 3;
        if (sound && old != *cur)
            Se_Play(SE_CURSOR);
    } else if (Released(pad, 3) == 1) {
        *cur = old + 1;
        if (max < *cur)
            *cur = wrap ? min : max;
        r = 4;
        if (sound && old != *cur)
            Se_Play(SE_CURSOR);
    }
    return r;
}

int MenuInput_SelectLeftRightShoulder(int *cur, int max, int min, bool wrap, bool sound)
{
    int r = 0;
    int old = *cur;
    Pad *pad = &g_Pad;
    if (Released(pad, 5) == 1 || Released(pad, 6) == 1) {
        *cur = old - 1;
        if (*cur < min)
            *cur = wrap ? max : min;
        r = 3;
        if (sound && old != *cur)
            Se_Play(SE_CURSOR);
    } else if (Released(pad, 3) == 1 || Released(pad, 7) == 1) {
        *cur = old + 1;
        if (max < *cur)
            *cur = wrap ? min : max;
        r = 4;
        if (sound && old != *cur)
            Se_Play(SE_CURSOR);
    }
    return r;
}

int MenuInput_SelectUpDown(int *cur, int max, int min, bool wrap)
{
    int r = 0;
    if (max <= 0)
        return r;
    int old = *cur;
    Pad *pad = &g_Pad;
    unsigned char next = Released(pad, 4);
    unsigned char nextRepeat = Pad_IsMenuRepeat((PadRepeat *)pad, 4);
    unsigned char prev = Released(pad, 2);
    unsigned char prevRepeat = Pad_IsMenuRepeat((PadRepeat *)pad, 2);
    if (next | nextRepeat) {
        if (++*cur >= max + 1)
            *cur = next ? (wrap ? min : max) : max;
        r = 2;
        if (old != *cur)
            Se_Play(SE_CURSOR);
    } else if (prev | prevRepeat) {
        if (--*cur < 0)
            *cur = prev ? (wrap ? max : min) : min;
        r = 1;
        if (old != *cur)
            Se_Play(SE_CURSOR);
    }
    return r;
}

int MenuInput_SelectLeftRightRepeat(int *cur, int max, int min, bool sound)
{
    int r = 0;
    Pad *pad = &g_Pad;
    unsigned char down = Released(pad, 3);
    unsigned char downRepeat = Pad_IsMenuRepeat((PadRepeat *)pad, 3);
    unsigned char up = Released(pad, 5);
    unsigned char upRepeat = Pad_IsMenuRepeat((PadRepeat *)pad, 5);
    if (down | downRepeat) {
        int old = *cur;
        if (++*cur >= max + 1)
            *cur = down ? min : max;
        r = 4;
        if (old != *cur && sound == 1)
            Se_Play(SE_CURSOR);
    } else if (up | upRepeat) {
        int old = *cur;
        if (--*cur < 0)
            *cur = up ? max : min;
        r = 3;
        if (old != *cur && sound == 1)
            Se_Play(SE_CURSOR);
    }
    return r;
}

int MenuInput_SelectUpDownWrap(Selection *position, int max, int min)
{
    int result = 0;
    int old = *((int *)position);
    int next = Pad_IsMenuRepeat((PadRepeat *)((char *)&g_Pad), 4);
    int prev = Pad_IsMenuRepeat((PadRepeat *)((char *)&g_Pad), 2);
    if (next) {
        ++*((int *)position);
        if (*((int *)position) > max)
            *((int *)position) = min;
        result = 2;
        if (*(volatile int *)((int *)position) != old)
            Se_Play(SE_CURSOR);
    } else if (prev) {
        --*((int *)position);
        if (*((int *)position) < 0)
            *((int *)position) = max;
        result = 1;
        if (*(volatile int *)((int *)position) != old)
            Se_Play(SE_CURSOR);
    }
    return result;
}

int MenuInput_ScrollList(int *top, int *cursor, int count, int rows)
{
    int result = 0;
    if (count <= 0 || rows <= 0)
        return result;
    Pad *pad = &g_Pad;
    unsigned char up = Released(pad, 2);
    unsigned char upRepeat = Pad_IsFastRepeat((PadRepeat *)pad, 2);
    unsigned char down = Released(pad, 4);
    unsigned char downRepeat = Pad_IsFastRepeat((PadRepeat *)pad, 4);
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

struct Slot {
    int a, n;
};

bool MenuInput_IsUpRepeat(bool playSe)
{
    bool r = ((unsigned char)(((Pad *)&g_Pad)->btn[2].pressed == 0) ||
                 Pad_IsFastRepeat((PadRepeat *)((Pad *)&g_Pad), 2) != 0)
                 ? 1
                 : 0;
    if (r && playSe)
        Se_Play(SE_CURSOR);
    return r;
}

bool MenuInput_IsDownRepeat(bool playSe)
{
    bool r = ((unsigned char)(((Pad *)&g_Pad)->btn[4].pressed == 0) ||
                 Pad_IsFastRepeat((PadRepeat *)((Pad *)&g_Pad), 4) != 0)
                 ? 1
                 : 0;
    if (r && playSe)
        Se_Play(SE_CURSOR);
    return r;
}

bool MenuInput_IsLeftRepeat(bool playSe)
{
    bool r = ((unsigned char)(((Pad *)&g_Pad)->btn[5].pressed == 0) ||
                 Pad_IsFastRepeat((PadRepeat *)((Pad *)&g_Pad), 5) != 0)
                 ? 1
                 : 0;
    if (r && playSe)
        Se_Play(SE_CURSOR);
    return r;
}

bool MenuInput_IsRightRepeat(bool playSe)
{
    bool r = ((unsigned char)(((Pad *)&g_Pad)->btn[3].pressed == 0) ||
                 Pad_IsFastRepeat((PadRepeat *)((Pad *)&g_Pad), 3) != 0)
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
