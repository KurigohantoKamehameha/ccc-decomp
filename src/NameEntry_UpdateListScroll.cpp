#include "game/layout.h"

extern "C" {
struct Pad { int f[0x20]; };
struct Pos { int row, col; };
struct S { char p[0x60]; Layout lay; char padC0[0x130]; char bar[0x9C]; char f28C[0x10]; int f29C, f2A0, f2A4; char seq[0x48]; char f2F0[0x20]; Pos cur, prev; char q[0x18]; int f338, f33C; unsigned char f340; unsigned char f341; unsigned char f342; };
extern Pad g_Pad; extern const char NameEntry_UpdateMessage_method[1], s_tab_add[1], s_select_base_add[1];
int NameEntry_IsState(void *, const char *); int Pad_IsMenuRepeat(Pad *, int); void Se_Play(int); int NameEntry_FindKanjiRow(S *, int, int *); void ScrollBar_ScrollDown(void *, int); void ScrollBar_ScrollUp(void *, int); void ScrollBar_ToTop(void *); void ScrollBar_ToEnd(void *); int CharTable_GetRowLength(void *, int); int NameEntry_GetScrollRows(S *); void Layout_ShowPartNamed(Layout *, const char *, int); void Layout_SetPartOffsetNamed(Layout *, const char *, void *);
}
inline int Abs(int x) { int r = x; if ((float)r < 0.0f) r = -x; return r; }
inline bool Same(const Pos &a, const Pos &b) { return a.row == b.row && a.col == b.col; }
extern "C" void NameEntry_UpdateListScroll(S *s)
{
    if (NameEntry_IsState(s->seq, NameEntry_UpdateMessage_method))
        return;
    if (s->f342)
        return;
    if (s->f341 != 1)
        return;
    int up = g_Pad.f[9] == 0;
    int upR = Pad_IsMenuRepeat(&g_Pad, 3);
    int dn = g_Pad.f[13] == 0;
    int dnR = Pad_IsMenuRepeat(&g_Pad, 5);
    int old = s->cur.row;
    if (up | upR) {
        int v = old + 1;
        s->cur.row = v;
        if (v >= 21)
            s->cur.row = up ? 0 : 20;
    } else if (dn | dnR) {
        int v = old - 1;
        s->cur.row = v;
        if (v < 0)
            s->cur.row = dn ? 20 : 0;
    }
    if (old != s->cur.row)
        Se_Play(2);
    int right = g_Pad.f[11] == 0;
    int rightR = Pad_IsMenuRepeat(&g_Pad, 4);
    int left = g_Pad.f[7] == 0;
    int leftR = Pad_IsMenuRepeat(&g_Pad, 2);
    int col = s->cur.col;
    int moved = 0;
    if (right | rightR) {
        if (s->f33C == 3 && s->cur.row != 0) {
            int r[2];
            r[0] = 0;
            r[1] = 0;
            if (NameEntry_FindKanjiRow(s, s->f2A0, r) == 1) {
                char *bar = s->bar;
                ScrollBar_ScrollDown(bar, 1);
                s->cur.col++;
                moved = 1;
                if (s->cur.col >= 5) {
                    s->cur.col = 4;
                    if (CharTable_GetRowLength(s->f28C, r[0]) >= 100) {
                        if (s->cur.col >= 4) {
                            s->f29C++;
                            int max = NameEntry_GetScrollRows(s);
                            if (max < s->f29C) {
                                if (right) {
                                    s->cur.col = 0;
                                    s->f29C = 0;
                                    ScrollBar_ToTop(bar);
                                } else if (rightR) {
                                    s->f29C = max;
                                    ScrollBar_ToEnd(bar);
                                    moved = 0;
                                }
                            }
                        }
                    } else if (right) {
                        s->cur.col = 0;
                        s->f29C = 0;
                        ScrollBar_ToTop(bar);
                    } else {
                        moved = 0;
                    }
                }
            }
        } else {
            s->cur.col = col + 1;
            if (s->cur.col >= 5)
                s->cur.col = right ? 0 : 4;
        }
    } else if (left | leftR) {
        if (s->f33C == 3 && s->cur.row != 0) {
            char *bar = s->bar;
            ScrollBar_ScrollUp(bar, 1);
            s->cur.col--;
            moved = 1;
            if (s->cur.col < 0) {
                s->cur.col = 0;
                if (s->cur.col <= 0) {
                    s->f29C--;
                    if (s->f29C < 0) {
                        if (left) {
                            s->cur.col = 4;
                            s->f29C = NameEntry_GetScrollRows(s);
                            ScrollBar_ToEnd(bar);
                        } else {
                            s->f29C = 0;
                            ScrollBar_ToTop(bar);
                            moved = 0;
                        }
                    }
                }
            }
        } else {
            s->cur.col = col - 1;
            if (s->cur.col < 0)
                s->cur.col = left ? 4 : 0;
        }
    }
    if (col != s->cur.col)
        moved = 1;
    if (moved == 1)
        Se_Play(2);
    if (old == 0 && s->cur.row != 0) {
        int d = s->f338 - s->cur.col;
        if (d < 0)
            ScrollBar_ScrollDown(s->bar, Abs(d));
        else if (d > 0)
            ScrollBar_ScrollUp(s->bar, Abs(d));
        s->f338 = s->cur.col;
    }
    if (old != 0 && s->cur.row == 0)
        s->f338 = s->cur.col;
    if (Same(s->prev, s->cur))
        Layout_ShowPartNamed(&s->lay, s_tab_add, 0);
    else
        Layout_ShowPartNamed(&s->lay, s_tab_add, 1);
    Layout_SetPartOffsetNamed(&s->lay, s_select_base_add, s->f2F0);
}
