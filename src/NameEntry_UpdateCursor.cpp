#include "game/vec.h"
#include "game/layout.h"

extern "C" {
struct P2 { int x, y; };
struct S { char p[0x60]; Layout lay; char padC0[0x130]; char f1F0[0x9C]; char f28C[0x10]; int f29C; void *f2A0; char f2A4[4]; char seq[0x68]; P2 f310, f318, f320; char q[0x14]; int f33C; };
extern const char NameEntry_UpdateMessage_method[1], s_tab_add[1]; extern int g_NameEntryCursorReady; extern Vec2 g_NameEntryCursorStep;
int NameEntry_IsState(void *, const char *); int MenuInput_IsCirclePressed(int); int MenuInput_IsTrianglePressed(int); int MenuInput_IsCrossPressed(int); void Layout_SetPartOffsetNamed(Layout *, const char *, Vec2WA *); int Se_Play(int); void ScrollBar_Setup(void *, float, float, float, int, int);
void *NameEntry_GetTableChar(S *, int); int NameEntry_FindKanjiRow(S *, void *, P2 *); int CharTable_GetRowLength(void *, int);
inline void Show(S *s, float x, float y, float z) { ScrollBar_Setup(s->f1F0, x, y, z, 0xFFB2E463, 0xFF323800); }
bool NameEntry_UpdateCursor(S *entry)
{
    if (!NameEntry_IsState(entry->seq, NameEntry_UpdateMessage_method)) {
        if (MenuInput_IsCirclePressed(-1)) {
            if (entry->f310.x == 0) {
                int y = entry->f310.y;
                if (y >= 0 && y < 3) {
                    entry->f33C = y;
                    Vec2WA v;
                    v.x = 0.0f;
                    v.y = y * 21.0f;
                    Layout_SetPartOffsetNamed(&entry->lay, s_tab_add, &v);
                    entry->f318 = entry->f310;
                    Se_Play(3);
                    Show(entry, 101.0f, 0.0f, 0.0f);
                    return true;
                }
            }
        } else if (MenuInput_IsTrianglePressed(0)) {
            if (entry->f33C == 3) {
                entry->f33C = 0;
                entry->f310 = entry->f320;
                Show(entry, 101.0f, 0.0f, 0.0f);
                Se_Play(6);
                return true;
            } else if (entry->f33C == 0) {
                void *t = entry->f2A0 = NameEntry_GetTableChar(entry, 0);
                if (t) {
                    P2 at;
                    at.x = 0;
                    at.y = 0;
                    if (NameEntry_FindKanjiRow(entry, t, &at) == 1) {
                        if (!g_NameEntryCursorReady) {
                            g_NameEntryCursorReady = 1;
                            g_NameEntryCursorStep.x = 19.0f;
                            g_NameEntryCursorStep.y = 19.0f;
                        }
                        entry->f29C = 0;
                        entry->f33C = 3;
                        int n = CharTable_GetRowLength(entry->f28C, at.x);
                        int rows = n / 20 + (n % 20 > 0);
                        if (rows >= 6)
                            Show(entry, 101.0f, rows * 17.6f, rows);
                        else
                            Show(entry, 101.0f, 0.0f, 0.0f);
                        entry->f320 = entry->f310;
                        entry->f310.x = 1;
                        entry->f310.y = 0;
                        Se_Play(6);
                        return true;
                    }
                }
                Se_Play(7);
            }
        } else if (MenuInput_IsCrossPressed(0)) {
            if (entry->f33C == 3) {
                entry->f33C = 0;
                entry->f310 = entry->f320;
                Show(entry, 101.0f, 0.0f, 0.0f);
                Se_Play(5);
                return true;
            }
        }
    }
    return false;
}
}
