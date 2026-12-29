#include "game/screen_state.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/name_entry_funcs.h"
#include "game/se_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/char_table_funcs.h"
#include "game/layout_funcs.h"
#include "game/se_ids.h"

extern "C" {
struct P2 {
    int x, y;
};

struct NameEntryView {
    char p[0x60];
    Layout lay;
    char padC0[0x130];
    char scrollBar[0x9C];
    char kanjiTable[0x10];
    int kanjiScroll;
    void *kanjiKey;
    char f2A4[4];
    char seq[0x68];
    P2 cursor, prevCursor, savedCursor;
    char q[0x14];
    int tableMode;
};

extern const char s_tab_add[1];
extern const ScreenStateFunc NameEntry_UpdateMessage_method;
extern int g_NameEntryCursorReady;
extern Vec2 g_NameEntryCursorStep;
void ScrollBar_Setup(void *, float, float, float, int, int);

inline void Show(NameEntryView *entry, float x, float y, float z)
{
    ScrollBar_Setup(entry->scrollBar, x, y, z, 0xFFB2E463, 0xFF323800);
}

bool NameEntry_UpdateCursor(NameEntryView *entry)
{
    if (!NameEntry_IsState((ScreenState *)entry->seq, NameEntry_UpdateMessage_method)) {
        if (MenuInput_IsCirclePressed(-1)) {
            if (entry->cursor.x == 0) {
                int y = entry->cursor.y;
                if (y >= 0 && y < 3) {
                    entry->tableMode = y;
                    Vec2WA v;
                    v.x = 0.0f;
                    v.y = y * 21.0f;
                    Layout_SetPartOffsetNamed(&entry->lay, s_tab_add, (const Vec2 *)&v);
                    entry->prevCursor = entry->cursor;
                    Se_Play(SE_CONFIRM);
                    Show(entry, 101.0f, 0.0f, 0.0f);
                    return true;
                }
            }
        } else if (MenuInput_IsTrianglePressed(0)) {
            if (entry->tableMode == 3) {
                entry->tableMode = 0;
                entry->cursor = entry->savedCursor;
                Show(entry, 101.0f, 0.0f, 0.0f);
                Se_Play(6);
                return true;
            } else if (entry->tableMode == 0) {
                void *t = entry->kanjiKey = NameEntry_GetTableChar((NameEntry *)entry, 0);
                if (t) {
                    P2 at;
                    at.x = 0;
                    at.y = 0;
                    if (NameEntry_FindKanjiRow((NameEntry *)entry, (const char *)t, (unsigned int *)&at) == 1) {
                        if (!g_NameEntryCursorReady) {
                            g_NameEntryCursorReady = 1;
                            g_NameEntryCursorStep.x = 19.0f;
                            g_NameEntryCursorStep.y = 19.0f;
                        }
                        entry->kanjiScroll = 0;
                        entry->tableMode = 3;
                        int n = CharTable_GetRowLength(entry->kanjiTable, at.x);
                        int rows = n / 20 + (n % 20 > 0);
                        if (rows >= 6)
                            Show(entry, 101.0f, rows * 17.6f, rows);
                        else
                            Show(entry, 101.0f, 0.0f, 0.0f);
                        entry->savedCursor = entry->cursor;
                        entry->cursor.x = 1;
                        entry->cursor.y = 0;
                        Se_Play(6);
                        return true;
                    }
                }
                Se_Play(SE_REFUSED);
            }
        } else if (MenuInput_IsCrossPressed(0)) {
            if (entry->tableMode == 3) {
                entry->tableMode = 0;
                entry->cursor = entry->savedCursor;
                Show(entry, 101.0f, 0.0f, 0.0f);
                Se_Play(SE_CANCEL);
                return true;
            }
        }
    }
    return false;
}
}
