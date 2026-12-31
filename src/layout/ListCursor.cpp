#include "game/list_cursor.h"
#include "game/list_cursor_funcs.h"
#include "game/mem_funcs.h"
#include "game/pad.h"
#include "game/pad_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#ifdef CCC_PORT
#include "menu_pointer.h"
#endif

void *ListCursor_Ctor(void *cursor)
{
    ListCursor_Reset((ListCursor *)cursor);
    return cursor;
}

void ListCursor_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

void ListCursor_Reset(ListCursor *cursor)
{
    cursor->index = 0;
    cursor->row = 0;
    cursor->repeat = 0;
}

inline bool Held(Pad *pad, int button)
{
    return pad->btn[button].pressed == 0 || pad->btn[button].pressed == 1;
}

inline int Min3(const int &a, const int &b)
{
    return a < b ? a : b;
}

int ListCursor_Update(ListCursor *cursor, int count, int rows, unsigned char *wrapped)
{
    rows = Min3(count, rows);
    int moved = 0;
    if (count > 0) {
#ifdef CCC_PORT
        MenuPointer_ReportList(cursor, cursor->index, count, cursor->row, rows);
#endif
        int oldIndex = cursor->index;
        if (!Held(&g_Pad, 2) && !Held(&g_Pad, 4))
            cursor->repeat = 0;
        if (Pad_IsFastRepeat((PadRepeat *)&g_Pad, PAD_UP)) {
            cursor->index--;
            if (cursor->index < 0) {
                if (cursor->repeat == 1) {
                    cursor->index = 0;
                    cursor->row = 0;
                } else {
                    cursor->index = count - 1;
                    cursor->row = rows - 1;
                    if (wrapped)
                        *wrapped = 1;
                }
            } else {
                cursor->row--;
                if (cursor->index <= 0) {
                    cursor->index = 0;
                    cursor->row = 0;
                } else {
                    cursor->row = cursor->row < 1 ? 1 : cursor->row;
                }
            }
            cursor->repeat = 1;
            moved = 1;
        } else if (Pad_IsFastRepeat((PadRepeat *)&g_Pad, PAD_DOWN)) {
            cursor->index++;
            if (cursor->index >= count) {
                if (cursor->repeat) {
                    cursor->index = count - 1;
                    cursor->row = rows - 1;
                } else {
                    cursor->index = 0;
                    cursor->row = 0;
                    if (wrapped)
                        *wrapped = 1;
                }
            } else {
                cursor->row++;
                if (cursor->index >= count - 1) {
                    cursor->index = count - 1;
                    cursor->row = rows - 1;
                } else if (cursor->row >= rows - 1) {
                    cursor->row = rows - 2;
                }
            }
            cursor->repeat = 1;
            moved = 2;
        }
        if (cursor->index != oldIndex)
            Se_Play(SE_CURSOR);
    }
    return moved;
}
