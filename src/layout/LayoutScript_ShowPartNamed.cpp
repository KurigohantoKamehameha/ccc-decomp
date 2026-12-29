#include "game/sg_funcs.h"
#include "game/layout_funcs.h"

struct E60 {
    int w[11];
    int f2C;
    int w2[3];
};

struct Sk {
    int a[5];
    E60 *f14;
};

struct E24 {
    int a, b, c;
    void *fC;
    int d, e;
};

extern "C" void LayoutScript_ShowPart(Layout *, int, unsigned char);

extern "C" void LayoutScript_ShowPartNamed(Layout *script, int id, unsigned char on)
{
    LayoutScript_ShowPart((Layout *)script, LayoutScript_FindPart((Script *)((Layout *)script), (const char *)id), on);
}
