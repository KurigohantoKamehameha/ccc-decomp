#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/name_entry.h"
#include "game/name_entry_funcs.h"
#include "game/libc_funcs.h"
#include "game/char_table_funcs.h"
#include "game/vec_copy.h"
extern "C" {

struct P2 {
    int x, y;

    P2()
    {
        x = 0;
        y = 0;
    }
};

extern const char s_tab_font00[UNSIZED], s_font_00_4[UNSIZED], s_select_add00[UNSIZED], s_select_add01[UNSIZED];
extern int g_NameEntryColorReady0, g_NameEntryColorReady1, g_NameEntryColorReady2;
extern Vec2 g_NameEntryColorPos0, g_NameEntryColorPos1, g_NameEntryColorPos2;
extern REF(const char) g_NameEntryHelp00Part;
LayoutColor Layout_GetPartColor(Layout *, Addr);
void Layout_GetPartPos(Layout *, Addr, Vec2Zero *);
int Layout_SetPartOffsetNamed(Layout *, const char *, Vec2Zero *);
void Layout_ShowPartNamed(Layout *, const char *, unsigned char);
void Layout_DrawText(Layout *, Vec2Zero *, Vec2 *, char *, int, int, int);

inline int At(NameEntry *entry)
{
    int x = entry->column;
    int y = entry->tab;
    return y * 20 + x + entry->kanjiScroll * 20;
}

inline int Sel(NameEntry *entry)
{
    int n = -1;
    if (entry->column > 0)
        n = At(entry);
    return n;
}

extern "C" Addr Layout_FindPart(Layout *layout, const char *name);

void NameEntry_UpdateTextColors(NameEntry *entry)
{
    unsigned char alpha = Layout_GetPartColor(&entry->layout, Layout_FindPart(&entry->layout, s_tab_font00)).rgba[3];
    if (entry->strings) {
        if (!g_NameEntryColorReady0) {
            g_NameEntryColorReady0 = 1;
            g_NameEntryColorPos0.x = 98.0f;
            g_NameEntryColorPos0.y = 0.0f;
        }
        if (!g_NameEntryColorReady1) {
            g_NameEntryColorReady1 = 1;
            g_NameEntryColorPos1.x = 0.0f;
            g_NameEntryColorPos1.y = 21.0f;
        }
        if (!g_NameEntryColorReady2) {
            g_NameEntryColorReady2 = 1;
            g_NameEntryColorPos2.x = 19.0f;
            g_NameEntryColorPos2.y = 19.0f;
        }
        Vec2Zero base;
        Layout_GetPartPos(&entry->layout, Layout_FindPart(&entry->layout, s_font_00_4), &base);
        base.y += g_NameEntryColorPos2.y * 0.5f - 1.0f;
        if (entry->tableMode == 3) {
            P2 found;
            if (NameEntry_FindKanjiRow(entry, (const char *)(*(REF(void) *)&entry->kanjiKey), (unsigned int *)&found) ==
                1) {
                int rowLength = CharTable_GetRowLength(&entry->kanjiTable, found.x);
                int total = 0, col = 0, row = 0;
                for (int i = entry->kanjiScroll * 20 + 1; i < rowLength; i++) {
                    char buf[4];
                    char *ch = 0;
                    if (CharTable_Get((Addr)&entry->kanjiTable, &ch, found.x, i) == 1) {
                        memset(buf, 0, 4);
                        buf[0] = ch[0];
                        buf[1] = ch[1];
                        Vec2Zero pos;
                        pos.x = base.x;
                        pos.y = base.y;
                        pos.x += g_NameEntryColorPos2.x * col + (col / 5) * 4 - (col / 5);
                        pos.y += (g_NameEntryColorPos2.y + 2.0f) * row;
                        LayoutColor color;
                        color.rgba[0] = 255;
                        color.rgba[1] = 255;
                        color.rgba[2] = 255;
                        color.rgba[3] = alpha;
                        if (i == Sel(entry)) {
                            color.rgba[0] = 13;
                            color.rgba[1] = 48;
                            color.rgba[2] = 72;
                        }
                        Layout_DrawText(&entry->layout, &pos, &g_NameEntryColorPos2, buf, color.word, 0, 3);
                        if (++col >= 20) {
                            row++;
                            col = 0;
                        }
                        total++;
                    }
                    if (total >= 100)
                        break;
                }
            }
        }
    }
    {
        Vec2Zero cursorOffset;
        if (entry->column == 0) {
            cursorOffset.x = entry->column;
            cursorOffset.y = entry->tab * 21;
            Layout_SetPartOffsetNamed(&entry->layout, s_select_add00, &cursorOffset);
        } else {
            cursorOffset.x = entry->column * 19 + (entry->column - 1) / 5 * 3 - 19;
            cursorOffset.y = entry->tab * 21;
            Layout_SetPartOffsetNamed(&entry->layout, s_select_add01, &cursorOffset);
        }
    }
    if (entry->tableMode == 0)
        Layout_ShowPartNamed(&entry->layout, g_NameEntryHelp00Part, 1);
    else
        Layout_ShowPartNamed(&entry->layout, g_NameEntryHelp00Part, 0);
}
}
