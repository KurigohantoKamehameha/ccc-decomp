#include "game/palette.h"

typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;

extern "C" void *memcpy(void *, const void *, unsigned int);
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

extern "C" void Palette_Rotate(Palette *p, u8 row, u8 start, u8 count, u8 back)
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
