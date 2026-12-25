#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/number_funcs.h"
#include "game/number_globals.h"
#include "game/text_globals.h"

extern "C" {
extern char g_NumberDigitImages[1];
extern float g_DigitHeight;
extern char s_fmt_d_2[1];
}

struct T {
    char b[0x1];
};

bool Number_Create(void)
{
    if (!g_Number) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(1);
        if (p) {
            Number_Ctor(p);
            r = p;
        }
        g_Number = (Number *)r;
    }
    return g_Number != 0;
}

struct Number {
    char data;
    ~Number();
};

inline Number *Number_Get(void)
{
    if (g_Number)
        return g_Number;
    return 0;
}

void Number_Delete(void)
{
    if (g_Number) {
        delete Number_Get();
        g_Number = 0;
    }
}

void Number_Draw(void *pos, int value, int width, unsigned int align, int color, int layer, int prio)
{
    float local_20[4];

    local_20[0] = 12.0;
    local_20[1] = 20.0;
    Number_DrawEx((int *)g_NumberDigitImages, (Vec2A *)local_20, (Vec2A *)((float *)pos), value, width, align, color,
        layer, prio, 0, 0);
    return;
}

void Number_CountDigits(int a)
{
    char buf[32];
    sprintf(buf, s_fmt_d_2, a);
}

void *Number_Ctor(void *p)
{
    return p;
}

void Number_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

void Number_StaticInit(void)
{
    g_DigitWidth = 6.0f;
    g_DigitHeight = 10.0f;
}
