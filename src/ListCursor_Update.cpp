#include "game/funcs.h"
extern "C" {
#include "game/pad.h"
unsigned char Pad_IsFastRepeat(Pad *, int);
}
struct Cursor { int cur, top; unsigned char repeat; };
inline bool Held(Pad *p, int i) { return p->btn[i].pressed == 0 || p->btn[i].pressed == 1; }
inline int Min3(const int &a, const int &b) { return a < b ? a : b; }
extern "C" int ListCursor_Update(Cursor *s, int count, int rows, unsigned char *wrapped)
{
    rows = Min3(count, rows);
    int r = 0;
    if (count > 0) {
        int old = s->cur;
        if (!Held(&g_Pad, 2) && !Held(&g_Pad, 4))
            s->repeat = 0;
        if (Pad_IsFastRepeat(&g_Pad, 2)) {
            s->cur--;
            if (s->cur < 0) {
                if (s->repeat == 1) {
                    s->cur = 0;
                    s->top = 0;
                } else {
                    s->cur = count - 1;
                    s->top = rows - 1;
                    if (wrapped)
                        *wrapped = 1;
                }
            } else {
                s->top--;
                if (s->cur <= 0) {
                    s->cur = 0;
                    s->top = 0;
                } else {
                    s->top = s->top < 1 ? 1 : s->top;
                }
            }
            s->repeat = 1;
            r = 1;
        } else if (Pad_IsFastRepeat(&g_Pad, 4)) {
            s->cur++;
            if (s->cur >= count) {
                if (s->repeat) {
                    s->cur = count - 1;
                    s->top = rows - 1;
                } else {
                    s->cur = 0;
                    s->top = 0;
                    if (wrapped)
                        *wrapped = 1;
                }
            } else {
                s->top++;
                if (s->cur >= count - 1) {
                    s->cur = count - 1;
                    s->top = rows - 1;
                } else if (s->top >= rows - 1) {
                    s->top = rows - 2;
                }
            }
            s->repeat = 1;
            r = 2;
        }
        if (s->cur != old)
            Se_Play(2);
    }
    return r;
}
