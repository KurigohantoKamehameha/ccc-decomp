#include "game/layout.h"
#include "game/sg.h"
#include "game/int_ring_funcs.h"
#include "game/layout_funcs.h"
#include "game/sg_funcs.h"

extern "C" {
extern const char *D_089B9518[9][2];

void Sg_RefreshUnlockedList(Sg *screen)
{
    Sg_BuildRings(screen);
    int count = Sg_CountUnlocked(screen) - 1;
    int j;
    for (j = 0; j < count; ++j) {
        IntRing_RotateBack((IntRing *)&screen->rings);
        IntRing_RotateBack(&screen->rings[1]);
    }
    int size = IntRing_GetOffset(&screen->rings[3]);
    int target = 9 - Sg_CountUnlocked(screen);
    while (size != target) {
        IntRing_RotateForward(&screen->rings[3]);
        size = IntRing_GetOffset(&screen->rings[3]);
    }
    unsigned i;
    for (i = 0; i < 8; ++i) {
        int id = 0;
        if (IntRing_Get(&screen->rings[3], &id, i + 1)) {
            const char *part = D_089B9518[i + 1][0];
            int value = Sg_GetEntryImage(screen, id);
            Layout_SetPartNamed(&screen->layout, part, value);
        }
    }
}
}
