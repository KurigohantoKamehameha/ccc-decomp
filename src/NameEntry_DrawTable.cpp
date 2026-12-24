#include "game/layout.h"
#include "game/name_entry.h"
extern "C" {
struct __attribute__((aligned(16))) V { float x, y; int z, w; V() {} V(float a, float b) { x = a; y = b; } };
union Color { int word; unsigned char rgba[4]; };

extern const char s_tab_font00[1], s_font_00_4[1]; extern int g_NameEntryTableReady0, g_NameEntryTableReady1, g_NameEntryTableReady2; extern V g_NameEntryTablePos0, g_NameEntryTablePos1, g_NameEntryTablePos2;
int Layout_FindPart(Layout *, const char *); void Layout_GetPartPos(Layout *, int, V *); Color Layout_GetPartColor(Layout *, int); const char *StringList_Find(void *, int); void Layout_DrawText(Layout *, V *, V *, const char *, Color, int, int); void func_089986A8(V *, const V *, const V *);
}
inline V Add(const V &a, const V &b) { V t; func_089986A8(&t, &a, &b); return t; }
inline void AddTo(V &d, const V &b) { d = Add(d, b); }
inline void SetRgb(Color &c, int r, int g, int b) { c.rgba[0] = r; c.rgba[1] = g; c.rgba[2] = b; }
inline void AddP(V *d, const V *b) { *d = Add(*d, *b); }
extern "C" void NameEntry_DrawTable(NameEntry *entry, bool a, void *b)
{
    Color c = Layout_GetPartColor(&entry->layout, Layout_FindPart(&entry->layout, s_tab_font00));
    unsigned char alpha = c.rgba[3];
    if (!entry->strings)
        return;
    if (!g_NameEntryTableReady0)
    {
        g_NameEntryTableReady0 = 1;
        g_NameEntryTablePos0.x = 98.0f;
        g_NameEntryTablePos0.y = 0.0f;
    }
    if (!g_NameEntryTableReady1)
    {
        g_NameEntryTableReady1 = 1;
        g_NameEntryTablePos1.x = 0.0f;
        g_NameEntryTablePos1.y = 21.0f;
    }
    if (!g_NameEntryTableReady2)
    {
        g_NameEntryTableReady2 = 1;
        g_NameEntryTablePos2.x = 19.0f;
        g_NameEntryTablePos2.y = 19.0f;
    }
    V p(0.0f, 0.0f);
    Layout_GetPartPos(&entry->layout, Layout_FindPart(&entry->layout, s_font_00_4), &p);
    p.y += g_NameEntryTablePos2.y * 0.5f - 1.0f;
    V q(p.x, p.y);
    int mode = entry->tableMode;
    int cur = entry->column;
    unsigned int idx = 0;
    switch (mode)
    {
    case 1:
        idx = 19;
        break;
    case 2:
        idx = 38;
        break;
    case 3:
        idx = -1;
        break;
    }
    int sel = -1;
    if (cur > 0)
        sel = entry->tab + (cur - 1) / 5 * 5 + idx;
    if (mode == 0 || mode == 1)
    {
        Color k1;
        for (int col = 0; col < 4; col++)
        {
            int arows = 5;
            if (col >= 3)
                arows = 4;
            for (int r = 0; r < arows; r++)
            {
                k1.rgba[3] = alpha;
                SetRgb(k1, 255, 255, 255);
                if (sel == idx)
                {
                    const char *t = StringList_Find(entry->strings, idx++);
                    if (t)
                    {
                        int m = (entry->column - 1) % 5;
                        V w1(q.x, q.y);
                        char b1[4];
                        b1[0] = 0; b1[1] = 0; b1[2] = 0;
                        b1[3] = 0;
                        for (int j = 0; j < 5; j++)
                        {
                            if (m == j)
                                SetRgb(k1, 13, 48, 72);
                            else
                                SetRgb(k1, 255, 255, 255);
                            b1[0] = t[j * 2];
                            b1[1] = t[j * 2 + 1];
                            Layout_DrawText(&entry->layout, &w1, &g_NameEntryTablePos2, b1, k1, 0, 3); w1.x += g_NameEntryTablePos2.x;
                        }
                    }
                }
                else
                {
                    const char *t = StringList_Find(entry->strings, idx++);
                    if (t)
                        Layout_DrawText(&entry->layout, &q, &g_NameEntryTablePos2, t, k1, 0, 3);
                }
                AddTo(q, g_NameEntryTablePos1);
            }
            AddP(&q, &g_NameEntryTablePos0);
            q.y = p.y;
        }
    }
    else
        if (mode == 2)
        {
            Color k2;
            for (int col = 0; col < 4; col++)
            {
                for (int r = 0; r < 5; r++)
                {
                    k2.rgba[3] = alpha;
                    SetRgb(k2, 255, 255, 255);
                    if (sel == idx)
                    {
                        const char *t = StringList_Find(entry->strings, idx++);
                        if (t)
                        {
                            int m = (entry->column - 1) % 5;
                            V w2(q.x, q.y); char b2[4]; b2[0] = 0; b2[1] = 0; b2[2] = 0; b2[3] = 0;
                            for (int j = 0; 5 > j; j++)
                            {
                                if (j == m)
                                    SetRgb(k2, 13, 48, 72);
                                else
                                    SetRgb(k2, 255, 255, 255);
                                b2[0] = t[j * 2];
                                b2[1] = t[j * 2 + 1];
                                Layout_DrawText(&entry->layout, &w2, &g_NameEntryTablePos2, b2, k2, 0, 3);
                                w2.x += g_NameEntryTablePos2.x;
                            }
                        }
                    }
                    else
                    {
                        const char *t = StringList_Find(entry->strings, idx++);
                        if (t)
                            Layout_DrawText(&entry->layout, &q, &g_NameEntryTablePos2, t, k2, 0, 3);
                    }
                    AddTo(q, g_NameEntryTablePos1);
                }
                AddP(&q, &g_NameEntryTablePos0);
                q.y = p.y;
            }
        }
}
