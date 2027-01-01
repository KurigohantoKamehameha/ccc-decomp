#include "game/by_language.h"
#include "game/unsized.h"
#include "game/screen_state.h"
#include "game/layout.h"
#include "game/char_table_funcs.h"
#include "game/layout_funcs.h"
#include "game/name_entry_funcs.h"
#include "game/pad_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/se_funcs.h"
#include "game/pad.h"
#include "game/se_ids.h"

extern "C" {

struct Pos {
    int row, col;
};

struct NameEntry {
    char p[0x60];
    Layout lay;
    char padC0[0x130];
    char bar[0x9C];
    char kanjiTable[0x10];
    int kanjiScroll, kanjiKey, f2A4;
    char seq[0x48];
    char cursorOffset[0x20];
    Pos cur, prev;
    char q[0x18];
    int lastColumn, tableMode;
    unsigned char edited;
    unsigned char tableOpen;
    unsigned char scrollLocked;
};

extern const char s_tab_add[UNSIZED], s_select_base_add[UNSIZED];
extern const ScreenStateFunc NameEntry_UpdateMessage_method;
}

inline int Abs(int x)
{
    int r = x;
    if ((float)r < 0.0f)
        r = -x;
    return r;
}

inline bool Same(const Pos &a, const Pos &b)
{
    return a.row == b.row && a.col == b.col;
}

static inline void ShowCursorMove(NameEntry *entry, int old, int moved)
{
    if (moved == 1)
        Se_Play(SE_CURSOR);
    if (old == 0 && entry->cur.row != 0) {
        int distance = entry->lastColumn - entry->cur.col;
        if (distance < 0)
            ScrollBar_ScrollDown((ScrollBar *)entry->bar, Abs(distance));
        else if (distance > 0)
            ScrollBar_ScrollUp((ScrollBar *)entry->bar, Abs(distance));
        entry->lastColumn = entry->cur.col;
    }
    if (old != 0 && entry->cur.row == 0)
        entry->lastColumn = entry->cur.col;
#ifdef CCC_PORT
    if (Language_Get() == LANGUAGE_ENGLISH && entry->prev.row == entry->cur.row && !entry->cur.col)
        Layout_ShowPartNamed(&entry->lay, s_tab_add, 0);
    else
#endif
        if (Same(entry->prev, entry->cur))
        Layout_ShowPartNamed(&entry->lay, s_tab_add, 0);
    else
        Layout_ShowPartNamed(&entry->lay, s_tab_add, 1);
    Layout_SetPartOffsetNamed(&entry->lay, s_select_base_add, (const Vec2 *)entry->cursorOffset);
}

static inline void MoveBetweenRows(NameEntry *entry, int up, int upRepeats, int down, int downRepeats, int old)
{
    if (up | upRepeats) {
        int row = old + 1;
        entry->cur.row = row;
        if (row >= 21)
            entry->cur.row = up ? 0 : 20;
    } else if (down | downRepeats) {
        int row = old - 1;
        entry->cur.row = row;
        if (row < 0)
            entry->cur.row = down ? 20 : 0;
    }
    if (old != entry->cur.row)
        Se_Play(SE_CURSOR);
}

void NameEntry_UpdateListScroll(NameEntry *entry)
{
    if (NameEntry_IsState((ScreenState *)entry->seq, NameEntry_UpdateMessage_method))
        return;
    if (entry->scrollLocked)
        return;
    if (entry->tableOpen != 1)
        return;
    int up = (&g_Pad.f0)[9] == 0;
    int upR = Pad_IsMenuRepeat((PadRepeat *)&g_Pad, PAD_RIGHT);
    int dn = (&g_Pad.f0)[13] == 0;
    int dnR = Pad_IsMenuRepeat((PadRepeat *)&g_Pad, PAD_LEFT);
    int old = entry->cur.row;
    MoveBetweenRows(entry, up, upR, dn, dnR, old);
    int right = (&g_Pad.f0)[11] == 0;
    int rightR = Pad_IsMenuRepeat((PadRepeat *)&g_Pad, PAD_DOWN);
    int left = (&g_Pad.f0)[7] == 0;
    int leftR = Pad_IsMenuRepeat((PadRepeat *)&g_Pad, PAD_UP);
    int col = entry->cur.col;
    int moved = 0;
    if (right | rightR) {
        if (entry->tableMode == 3 && entry->cur.row != 0) {
            int r[2];
            r[0] = 0;
            r[1] = 0;
            if (NameEntry_FindKanjiRow(
                    (NameEntry *)entry, (const char *)AS_POINTER(entry->kanjiKey), (unsigned int *)r) == 1) {
                char *bar = entry->bar;
                ScrollBar_ScrollDown((ScrollBar *)bar, 1);
                entry->cur.col++;
                moved = 1;
                if (entry->cur.col >= 5) {
                    entry->cur.col = 4;
                    if (CharTable_GetRowLength(entry->kanjiTable, r[0]) >= 100) {
                        if (entry->cur.col >= 4) {
                            entry->kanjiScroll++;
                            int max = NameEntry_GetScrollRows(entry);
                            if (max < entry->kanjiScroll) {
                                if (right) {
                                    entry->cur.col = 0;
                                    entry->kanjiScroll = 0;
                                    ScrollBar_ToTop((ScrollBar *)bar);
                                } else if (rightR) {
                                    entry->kanjiScroll = max;
                                    ScrollBar_ToEnd((ScrollBar *)bar);
                                    moved = 0;
                                }
                            }
                        }
                    } else if (right) {
                        entry->cur.col = 0;
                        entry->kanjiScroll = 0;
                        ScrollBar_ToTop((ScrollBar *)bar);
                    } else {
                        moved = 0;
                    }
                }
            }
        } else {
            entry->cur.col = col + 1;
            if (entry->cur.col >= 5)
                entry->cur.col = right ? 0 : 4;
        }
    } else if (left | leftR) {
        if (entry->tableMode == 3 && entry->cur.row != 0) {
            char *bar = entry->bar;
            ScrollBar_ScrollUp((ScrollBar *)bar, 1);
            entry->cur.col--;
            moved = 1;
            if (entry->cur.col < 0) {
                entry->cur.col = 0;
                if (entry->cur.col <= 0) {
                    entry->kanjiScroll--;
                    if (entry->kanjiScroll < 0) {
                        if (left) {
                            entry->cur.col = 4;
                            entry->kanjiScroll = NameEntry_GetScrollRows(entry);
                            ScrollBar_ToEnd((ScrollBar *)bar);
                        } else {
                            entry->kanjiScroll = 0;
                            ScrollBar_ToTop((ScrollBar *)bar);
                            moved = 0;
                        }
                    }
                }
            }
        } else {
            entry->cur.col = col - 1;
            if (entry->cur.col < 0)
                entry->cur.col = left ? 4 : 0;
        }
    }
#ifdef CCC_PORT
    // There is only one table of letters, so the buttons for the two others are left out.
    if (Language_Get() == LANGUAGE_ENGLISH && entry->cur.row == 0 && (entry->cur.col == 1 || entry->cur.col == 2))
        entry->cur.col = old == 0 && col == 3 ? 0 : 3;
#endif
    if (col != entry->cur.col)
        moved = 1;
    ShowCursorMove(entry, old, moved);
}
