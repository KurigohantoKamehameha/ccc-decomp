#include "game/layout.h"
#include "game/sg.h"
#include "game/int_ring_funcs.h"
#include "game/layout_funcs.h"
#include "game/sg_funcs.h"
#include "game/sg_globals.h"
extern "C" {
struct Entry {
    const char *name;
    int x;
};

extern const char s_chr_bg00_00[1];

inline int ItemAt(Sg *s, int j)
{
    return ((int *)&s->entryImages)[j];
}

inline int ItemC(const Sg *s, int j)
{
    return ((int *)&s->entryImages)[j];
}

inline int &ItemR(Sg *s, int j)
{
    return ((int *)&s->entryImages)[j];
}

inline int ItemU(Sg *s, unsigned int j)
{
    return ((int *)&s->entryImages)[j];
}

void Sg_SetupListParts(Sg *sg)
{
    const int last = 8;
    for (unsigned int i = 0; i < 10; i++)
        Layout_SetPartNamed(&sg->layout, ((const Entry *)D_089B9518)[i].name, 0x2580001);
    {
        int k = 0;
        int j = 0;
        for (unsigned int i = 0; i < 10; i++) {
            if (i == 0)
                continue;
            if (i == 9)
                continue;
            if (j < sg->entryCount) {
                int q = j;
                int v = ((int *)&sg->entryImages)[q];
                if (v != 0x2580018) {
                    Layout_SetPartNamed(&sg->layout, ((const Entry *)D_089B9518)[last - k].name, v);
                    k++;
                }
                j++;
            }
        }
    }
    IntRing_NewOrFail(&sg->rings[2], 10);
    for (unsigned int i = 0; i < 10; i++) {
        int v = -1;
        Layout_GetPartImageNamed(&sg->layout, ((const Entry *)D_089B9518)[i].name, &v);
        IntRing_Set(&sg->rings[2], &v, i);
    }
    IntRing_NewOrFail(&sg->rings[3], 9);
    for (unsigned int i = 0; i < IntRing_GetSize(&sg->rings[3]); i++) {
        int v = 9;
        IntRing_Set(&sg->rings[3], &v, i);
    }
    int n = sg->entryCount;
    for (int i = 0; i < n; i++) {
        int v = sg->entryIds[i];
        IntRing_Set(&sg->rings[3], &v, last - i);
    }
    Sg_BuildRings(sg);
    if (Sg_IsAllUnlocked(sg))
        Layout_SetPartNamed(&sg->layout, s_chr_bg00_00, 0x258000C);
}
}
