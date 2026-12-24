#include "game/vec.h"
#include "game/layout.h"

extern "C" {
struct __attribute__((aligned(16))) V { float x, y; V() { x = 0.0f; y = 0.0f; } V(float a, float b) { x = a; y = b; } };
struct P2 { int x, y; P2() { x = 0; y = 0; } };
union Color { int word; unsigned char rgba[4]; };
struct S { char p[0x60]; Layout lay; char padC0[0x1CC]; char f28C[0x10]; int f29C; void *f2A0; int f2A4; char q[0x68]; int f310, f314; char r[0x24]; int f33C; };
extern const char s_tab_font00[1], s_font_00_4[1], s_select_add00[1], s_select_add01[1]; extern int g_NameEntryColorReady0, g_NameEntryColorReady1, g_NameEntryColorReady2; extern Vec2 g_NameEntryColorPos0, g_NameEntryColorPos1, g_NameEntryColorPos2; extern const char *g_NameEntryHelp00Part;
int Layout_FindPart(Layout *, const char *); Color Layout_GetPartColor(Layout *, int); void Layout_GetPartPos(Layout *, int, V *); int NameEntry_FindKanjiRow(S *, void *, P2 *); int CharTable_GetRowLength(void *, int); int CharTable_Get(void *, char **, int, int); void *memset(void *, int, unsigned int); void Layout_SetPartOffsetNamed(Layout *, const char *, V *); void Layout_ShowPartNamed(Layout *, const char *, int);
void Layout_DrawText(Layout *, V *, Vec2 *, char *, int, int, int);
inline int At(S *s) { int x = s->f310; int y = s->f314; return y * 20 + x + s->f29C * 20; }
inline int Sel(S *s) { int n = -1; if (s->f310 > 0) n = At(s); return n; }
void NameEntry_UpdateTextColors(S *s)
{
    unsigned char al = Layout_GetPartColor(&s->lay, Layout_FindPart(&s->lay, s_tab_font00)).rgba[3];
    if (s->f2A4) {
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
        Layout_GetPartPos(&s->lay, Layout_FindPart(&s->lay, s_font_00_4), &base);
        base.y += g_NameEntryColorPos2.y * 0.5f - 1.0f;
        if (s->f33C == 3) {
            P2 at;
            if (NameEntry_FindKanjiRow(s, s->f2A0, &at) == 1) {
                int n = CharTable_GetRowLength(s->f28C, at.x);
                int total = 0, col = 0, row = 0;
                for (int i = s->f29C * 20 + 1; i < n; i++) {
                    char buf[4];
                    char *ch = 0;
                    if (CharTable_Get(s->f28C, &ch, at.x, i) == 1) {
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
                        if (i == Sel(s)) {
                            k.rgba[0] = 13;
                            k.rgba[1] = 48;
                            k.rgba[2] = 72;
                        }
                        Layout_DrawText(&s->lay, &pos, &g_NameEntryColorPos2, buf, k.word, 0, 3);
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
        if (s->f310 == 0) {
            cur.x = s->f310;
            cur.y = s->f314 * 21;
            Layout_SetPartOffsetNamed(&s->lay, s_select_add00, &cur);
        } else {
            cur.x = s->f310 * 19 + (s->f310 - 1) / 5 * 3 - 19;
            cur.y = s->f314 * 21;
            Layout_SetPartOffsetNamed(&s->lay, s_select_add01, &cur);
        }
    }
    if (s->f33C == 0)
        Layout_ShowPartNamed(&s->lay, g_NameEntryHelp00Part, 1);
    else
        Layout_ShowPartNamed(&s->lay, g_NameEntryHelp00Part, 0);
}
}
