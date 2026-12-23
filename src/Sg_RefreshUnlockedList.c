#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
typedef struct {
    char pad[0x50];
    Layout layout; char padB0[0x35F0];
    char first[0x10];
    char second[0x20];
    char queue[1];
} Screen;

extern const char *D_089B9518[9][2];
extern void Sg_BuildRings(Screen *);
extern int Sg_CountUnlocked(Screen *);
extern void IntRing_RotateBack(void *);
extern int IntRing_GetOffset(void *);
extern void IntRing_RotateForward(void *);
extern int IntRing_Get(void *, int *, unsigned);
extern int Sg_GetEntryImage(Screen *, int);

void Sg_RefreshUnlockedList(Screen *screen)
{
    Sg_BuildRings(screen);
    int count = Sg_CountUnlocked(screen) - 1;
    int j;
    for (j = 0; j < count; ++j) {
        IntRing_RotateBack(screen->first);
        IntRing_RotateBack(screen->second);
    }
    int size = IntRing_GetOffset(screen->queue);
    int target = 9 - Sg_CountUnlocked(screen);
    while (size != target) {
        IntRing_RotateForward(screen->queue);
        size = IntRing_GetOffset(screen->queue);
    }
    unsigned i;
    for (i = 0; i < 8; ++i) {
        int id = 0;
        if (IntRing_Get(screen->queue, &id, i + 1)) {
            const char *part = D_089B9518[i + 1][0];
            int value = Sg_GetEntryImage(screen, id);
            Layout_SetPartNamed(&screen->layout, part, value);
        }
    }
}
