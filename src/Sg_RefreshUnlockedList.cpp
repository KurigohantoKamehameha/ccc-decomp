#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/sg.h"

extern "C" {
extern const char *D_089B9518[9][2];
extern void Sg_BuildRings(Sg *);
extern int Sg_CountUnlocked(Sg *);
extern void IntRing_RotateBack(void *);
extern int IntRing_GetOffset(void *);
extern void IntRing_RotateForward(void *);
extern int IntRing_Get(void *, int *, unsigned);
extern int Sg_GetEntryImage(Sg *, int);

void Sg_RefreshUnlockedList(Sg *screen)
{
    Sg_BuildRings(screen);
    int count = Sg_CountUnlocked(screen) - 1;
    int j;
    for (j = 0; j < count; ++j) {
        IntRing_RotateBack(((char *)&screen->rings));
        IntRing_RotateBack(((char *)&screen->rings[1]));
    }
    int size = IntRing_GetOffset(((char *)&screen->rings[3]));
    int target = 9 - Sg_CountUnlocked(screen);
    while (size != target) {
        IntRing_RotateForward(((char *)&screen->rings[3]));
        size = IntRing_GetOffset(((char *)&screen->rings[3]));
    }
    unsigned i;
    for (i = 0; i < 8; ++i) {
        int id = 0;
        if (IntRing_Get(((char *)&screen->rings[3]), &id, i + 1)) {
            const char *part = D_089B9518[i + 1][0];
            int value = Sg_GetEntryImage(screen, id);
            Layout_SetPartNamed(&screen->layout, (int)part, value);
        }
    }
}
}
