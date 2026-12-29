#include "game/menu_input_funcs.h"
#include "game/pad.h"
#include "game/pad_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"

static inline unsigned char Released(Pad *pad, int i)
{
    return pad->btn[i].pressed == 0;
}

int MenuInput_SelectLeftRight(int *cur, int max, int min, unsigned char wrap, unsigned char sound)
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

int MenuInput_SelectLeftRightShoulder(int *cur, int max, int min, unsigned char wrap, unsigned char sound)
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

int MenuInput_SelectUpDown(int *cur, int max, int min, unsigned char wrap)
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

int MenuInput_SelectLeftRightRepeat(int *cur, int max, int min, unsigned char sound)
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

int MenuInput_IsCrossPressed(int arg0)
{
    int temp_a1;

    temp_a1 = (g_Pad.btn[PAD_CROSS].pressed == PAD_PRESSED) & 0xFF;
    if (temp_a1 != 0) {
        if (arg0 & 0xFF) {
            Se_Play(SE_CANCEL);
        }
        return 1;
    }
    return 0;
}

int MenuInput_IsTrianglePressed(int arg0)
{
    int temp_a1;

    temp_a1 = (g_Pad.btn[PAD_TRIANGLE].pressed == PAD_PRESSED) & 0xFF;
    if (temp_a1 != 0) {
        if (arg0 & 0xFF) {
            Se_Play(6);
        }
        return 1;
    }
    return 0;
}

int MenuInput_IsSquarePressed(int arg0)
{
    int temp_a1;

    temp_a1 = (g_Pad.btn[PAD_SQUARE].pressed == PAD_PRESSED) & 0xFF;
    if (temp_a1 != 0) {
        if (arg0 & 0xFF) {
            Se_Play(6);
        }
        return 1;
    }
    return 0;
}

int MenuInput_IsSelectPressed(int arg0)
{
    int temp_a1;

    temp_a1 = (g_Pad.btn[PAD_SELECT].pressed == PAD_PRESSED) & 0xFF;
    if (temp_a1 != 0) {
        if (arg0 & 0xFF) {
            Se_Play(6);
        }
        return 1;
    }
    return 0;
}

int MenuInput_IsUpPressed(int playSe)
{
    int pressed = g_Pad.btn[PAD_UP].pressed == PAD_PRESSED;
    if (pressed != 0 && (playSe & 0xFF)) {
        Se_Play(SE_CURSOR);
    }
    return pressed;
}

int MenuInput_IsDownPressed(int playSe)
{
    int pressed = g_Pad.btn[PAD_DOWN].pressed == PAD_PRESSED;
    if (pressed != 0 && (playSe & 0xFF)) {
        Se_Play(SE_CURSOR);
    }
    return pressed;
}

int MenuInput_IsLeftPressed(int playSe)
{
    int pressed = g_Pad.btn[PAD_LEFT].pressed == PAD_PRESSED;
    if (pressed != 0 && (playSe & 0xFF)) {
        Se_Play(SE_CURSOR);
    }
    return pressed;
}

int MenuInput_IsRightPressed(int playSe)
{
    int pressed = g_Pad.btn[PAD_RIGHT].pressed == PAD_PRESSED;
    if (pressed != 0 && (playSe & 0xFF)) {
        Se_Play(SE_CURSOR);
    }
    return pressed;
}

int MenuInput_IsLPressed(int playSe)
{
    int pressed = g_Pad.btn[PAD_L].pressed == PAD_PRESSED;
    if (pressed != 0 && (playSe & 0xFF)) {
        Se_Play(6);
    }
    return pressed;
}

int MenuInput_IsRPressed(int playSe)
{
    int pressed = g_Pad.btn[PAD_R].pressed == PAD_PRESSED;
    if (pressed != 0 && (playSe & 0xFF)) {
        Se_Play(6);
    }
    return pressed;
}

struct Slot {
    int a, n;
};

struct S {
    char pad[0x8];
    struct Slot slot[8];
};

unsigned char MenuInput_IsUpRepeat(unsigned char flag)
{
    unsigned char r =
        ((unsigned char)(((S *)&g_Pad)->slot[2].n == 0) || Pad_IsFastRepeat((PadRepeat *)((S *)&g_Pad), 2) != 0) ? 1
                                                                                                                 : 0;
    if (r && flag)
        Se_Play(SE_CURSOR);
    return r;
}

unsigned char MenuInput_IsDownRepeat(unsigned char flag)
{
    unsigned char r =
        ((unsigned char)(((S *)&g_Pad)->slot[4].n == 0) || Pad_IsFastRepeat((PadRepeat *)((S *)&g_Pad), 4) != 0) ? 1
                                                                                                                 : 0;
    if (r && flag)
        Se_Play(SE_CURSOR);
    return r;
}

unsigned char MenuInput_IsLeftRepeat(unsigned char flag)
{
    unsigned char r =
        ((unsigned char)(((S *)&g_Pad)->slot[5].n == 0) || Pad_IsFastRepeat((PadRepeat *)((S *)&g_Pad), 5) != 0) ? 1
                                                                                                                 : 0;
    if (r && flag)
        Se_Play(SE_CURSOR);
    return r;
}

unsigned char MenuInput_IsRightRepeat(unsigned char flag)
{
    unsigned char r =
        ((unsigned char)(((S *)&g_Pad)->slot[3].n == 0) || Pad_IsFastRepeat((PadRepeat *)((S *)&g_Pad), 3) != 0) ? 1
                                                                                                                 : 0;
    if (r && flag)
        Se_Play(SE_CURSOR);
    return r;
}

int MenuInput_IsLHeld(void)
{
    int var_a1;

    var_a1 = 0;
    if ((g_Pad.btn[PAD_L].pressed == PAD_PRESSED) || (g_Pad.btn[PAD_L].pressed == PAD_HELD)) {
        var_a1 = 1;
    }
    return var_a1 & 0xFF;
}

int MenuInput_IsRHeld(void)
{
    int var_a1;

    var_a1 = 0;
    if ((g_Pad.btn[PAD_R].pressed == PAD_PRESSED) || (g_Pad.btn[PAD_R].pressed == PAD_HELD)) {
        var_a1 = 1;
    }
    return var_a1 & 0xFF;
}

int MenuInput_IsLeftRightPressed(int arg0)
{
    char new_var;
    int temp_s0;
    temp_s0 = 0xFF;
    temp_s0 = arg0 & temp_s0;
    if (MenuInput_IsLeftPressed(temp_s0) == 1) {
        new_var = 1;
        return new_var;
    }
    return MenuInput_IsRightPressed(temp_s0);
}

#define true 1

unsigned char MenuInput_IsLeftRightShoulderPressed(unsigned char param_1)
{
    int iVar1;

    iVar1 = MenuInput_IsLeftRightPressed(param_1);
    if (iVar1 == 1) {
        return true;
    }
    iVar1 = MenuInput_IsLPressed(param_1);
    if (iVar1 == 1) {
        return true;
    }
    iVar1 = MenuInput_IsRPressed(param_1);
    return iVar1 == 1;
}
