#include "game/funcs.h"
extern "C" {
#include "game/pad.h"
#include "game/list_cursor.h"
unsigned char Pad_IsFastRepeat(Pad *, int);
}

inline bool Held(Pad *p, int i) { return p->btn[i].pressed == 0 || p->btn[i].pressed == 1; }
inline int Min3(const int &a, const int &b) { return a < b ? a : b; }
extern "C" int ListCursor_Update(ListCursor *s, int count, int rows, unsigned char *wrapped)
{
    rows = Min3(count, rows);
    int r = 0;
    if (count > 0) {
        int old = s->index;
        if (!Held(&g_Pad, 2) && !Held(&g_Pad, 4))
            s->repeat = 0;
        if (Pad_IsFastRepeat(&g_Pad, 2)) {
            s->index--;
            if (s->index < 0) {
                if (s->repeat == 1) {
                    s->index = 0;
                    s->row = 0;
                } else {
                    s->index = count - 1;
                    s->row = rows - 1;
                    if (wrapped)
                        *wrapped = 1;
                }
            } else {
                s->row--;
                if (s->index <= 0) {
                    s->index = 0;
                    s->row = 0;
                } else {
                    s->row = s->row < 1 ? 1 : s->row;
                }
            }
            s->repeat = 1;
            r = 1;
        } else if (Pad_IsFastRepeat(&g_Pad, 4)) {
            s->index++;
            if (s->index >= count) {
                if (s->repeat) {
                    s->index = count - 1;
                    s->row = rows - 1;
                } else {
                    s->index = 0;
                    s->row = 0;
                    if (wrapped)
                        *wrapped = 1;
                }
            } else {
                s->row++;
                if (s->index >= count - 1) {
                    s->index = count - 1;
                    s->row = rows - 1;
                } else if (s->row >= rows - 1) {
                    s->row = rows - 2;
                }
            }
            s->repeat = 1;
            r = 2;
        }
        if (s->index != old)
            Se_Play(2);
    }
    return r;
}
