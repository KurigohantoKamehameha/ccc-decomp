#include "game/funcs.h"
extern "C" {
#include "game/pad.h"
unsigned char Pad_IsFastRepeat(Pad *, int);
}

static inline unsigned char Released(Pad *pad, int i)
{
    return pad->btn[i].pressed == 0;
}

extern "C" int MenuInput_ScrollList(int *top, int *cursor, int count, int rows)
{
    int result = 0;
    if (count <= 0 || rows <= 0)
        return result;
    Pad *pad = &g_Pad;
    unsigned char up = Released(pad, 2);
    unsigned char upRepeat = Pad_IsFastRepeat(pad, 2);
    unsigned char down = Released(pad, 4);
    unsigned char downRepeat = Pad_IsFastRepeat(pad, 4);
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
            Se_Play(2);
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
            Se_Play(2);
    }
    return result;
}
