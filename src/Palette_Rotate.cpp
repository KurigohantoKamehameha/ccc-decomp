#include "game/palette.h"
#include "game/libc_funcs.h"

typedef unsigned short u16;
typedef unsigned int u32;

#define ROTATE(T)                                                                                                      \
    {                                                                                                                  \
        T saved;                                                                                                       \
        T *c = (T *)p->colors + row * 16;                                                                              \
        if (back == 0) {                                                                                               \
            memcpy(&saved, &c[from], sizeof(T));                                                                       \
            memcpy(&c[from], &c[to], (count - 1) * sizeof(T));                                                         \
            memcpy(&c[from + count - 1], &saved, sizeof(T));                                                           \
        } else {                                                                                                       \
            memcpy(&saved, &c[from], sizeof(T));                                                                       \
            int last = from - 1;                                                                                       \
            for (int i = 0; i < count - 1; i++, last--) {                                                              \
                const T *src = &c[last];                                                                               \
                memcpy(&c[from - i], src, sizeof(T));                                                                  \
            }                                                                                                          \
            memcpy(&c[start], &saved, sizeof(T));                                                                      \
        }                                                                                                              \
    }

extern "C" void Palette_Rotate(Palette *p, unsigned char row, unsigned char start, unsigned char count, unsigned char back)
{
    int from = start, to;
    if (count == 0)
        return;
    if (back == 1) {
        from = start + count - 1;
        to = start;
    } else {
        to = start + 1;
    }
    switch (p->format) {
    case 3:
        ROTATE(u32)
        break;
    case 0:
    case 1:
    case 2:
        ROTATE(u16)
        break;
    }
}
