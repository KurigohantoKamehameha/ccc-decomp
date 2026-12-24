#include "game/vec.h"
#include "game/layout.h"
#include "game/name_entry.h"
extern "C" {
struct __attribute__((aligned(16))) V {
    float x, y;

    V()
    {
        x = 0.0f;
        y = 0.0f;
    }

    V(float a, float b)
    {
        x = a;
        y = b;
    }
};

struct P2 {
    int x, y;

    P2()
    {
        x = 0;
        y = 0;
    }
};

union Color {
    int word;
    unsigned char rgba[4];
};

extern const char s_tab_font00[1], s_font_00_4[1], s_select_add00[1], s_select_add01[1];
extern int g_NameEntryColorReady0, g_NameEntryColorReady1, g_NameEntryColorReady2;
extern Vec2 g_NameEntryColorPos0, g_NameEntryColorPos1, g_NameEntryColorPos2;
extern const char *g_NameEntryHelp00Part;
int Layout_FindPart(Layout *, const char *);
Color Layout_GetPartColor(Layout *, int);
void Layout_GetPartPos(Layout *, int, V *);
int NameEntry_FindKanjiRow(NameEntry *, void *, P2 *);
int CharTable_GetRowLength(void *, int);
int CharTable_Get(void *, char **, int, int);
void *memset(void *, int, unsigned int);
void Layout_SetPartOffsetNamed(Layout *, const char *, V *);
void Layout_ShowPartNamed(Layout *, const char *, int);
void Layout_DrawText(Layout *, V *, Vec2 *, char *, int, int, int);

inline int At(NameEntry *s)
{
    int x = s->column;
    int y = s->tab;
    return y * 20 + x + s->kanjiScroll * 20;
}

inline int Sel(NameEntry *s)
{
    int n = -1;
    if (s->column > 0)
        n = At(s);
    return n;
}

void NameEntry_UpdateTextColors(NameEntry *entry)
{
    unsigned char al = Layout_GetPartColor(&entry->layout, Layout_FindPart(&entry->layout, s_tab_font00)).rgba[3];
    if ((*(int *)&entry->strings)) {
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
        V base;
        Layout_GetPartPos(&entry->layout, Layout_FindPart(&entry->layout, s_font_00_4), &base);
        base.y += g_NameEntryColorPos2.y * 0.5f - 1.0f;
        if (entry->tableMode == 3) {
            P2 at;
            if (NameEntry_FindKanjiRow(entry, (*(void **)&entry->kanjiKey), &at) == 1) {
                int n = CharTable_GetRowLength(((char *)&entry->kanjiTable), at.x);
                int total = 0, col = 0, row = 0;
                for (int i = entry->kanjiScroll * 20 + 1; i < n; i++) {
                    char buf[4];
                    char *ch = 0;
                    if (CharTable_Get(((char *)&entry->kanjiTable), &ch, at.x, i) == 1) {
                        memset(buf, 0, 4);
                        buf[0] = ch[0];
                        buf[1] = ch[1];
                        V pos;
                        pos.x = base.x;
                        pos.y = base.y;
                        pos.x += g_NameEntryColorPos2.x * col + (col / 5) * 4 - (col / 5);
                        pos.y += (g_NameEntryColorPos2.y + 2.0f) * row;
                        Color k;
                        k.rgba[0] = 255;
                        k.rgba[1] = 255;
                        k.rgba[2] = 255;
                        k.rgba[3] = al;
                        if (i == Sel(entry)) {
                            k.rgba[0] = 13;
                            k.rgba[1] = 48;
                            k.rgba[2] = 72;
                        }
                        Layout_DrawText(&entry->layout, &pos, &g_NameEntryColorPos2, buf, k.word, 0, 3);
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
        V cur;
        if (entry->column == 0) {
            cur.x = entry->column;
            cur.y = entry->tab * 21;
            Layout_SetPartOffsetNamed(&entry->layout, s_select_add00, &cur);
        } else {
            cur.x = entry->column * 19 + (entry->column - 1) / 5 * 3 - 19;
            cur.y = entry->tab * 21;
            Layout_SetPartOffsetNamed(&entry->layout, s_select_add01, &cur);
        }
    }
    if (entry->tableMode == 0)
        Layout_ShowPartNamed(&entry->layout, g_NameEntryHelp00Part, 1);
    else
        Layout_ShowPartNamed(&entry->layout, g_NameEntryHelp00Part, 0);
}
}
