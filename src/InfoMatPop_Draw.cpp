#include "game/layout.h"
#include "game/chunk_funcs.h"
#include "game/info_mat_pop_funcs.h"
#include "game/layout_funcs.h"

struct B0 {
    char p[0x44];
    virtual void v0();
    virtual void v1();
};

struct B : B0 {
    char q[0x50 - 0x48];
};

struct C {
    float a;
    float b;
} __attribute__((aligned(16)));

struct O {
    char p[0x50];
    char layout[0x60];
    B b[4];
    char q[0x200 - 0x1F0];
    int phase;
    char r[4];
    char text[0x14];
    int iconCount;
};

extern "C" float g_LayoutTextOffsetY;
extern "C" char s_font_00_2[1];
extern "C" float g_LayoutTextScale[1];
extern "C" void Layout_DrawTextNamed(void *, char *, float *, unsigned char *, C *, int, int, int, int);

void InfoMatPop_Draw(void *o)
{
    if (((O *)o)->phase != 4) {
        int i;
        unsigned char *ch;
        C c;
        Layout_Draw((Layout *)(((O *)o)->layout));
        for (i = 0; i < ((O *)o)->iconCount; i++)
            ((O *)o)->b[i].v1();
        ch = (unsigned char *)Chunk_Find(((O *)o)->text, 0);
        c.a = 0;
        c.b = g_LayoutTextOffsetY;
        Layout_DrawTextNamed(((O *)o)->layout, s_font_00_2, g_LayoutTextScale, ch, &c, 0, 3, -1, 0);
    }
}
