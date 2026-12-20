#include "game/funcs.h"
#include "game/protos.h"
typedef struct {
    char pad[0x50];
    char layout[0x36A0 - 0x50];
    char first[0x10];
    char second[0x20];
    char queue[1];
} Screen;

extern const char *D_089B9518[9][2];
extern void func_0889E138(Screen *);
extern int Sg_CountUnlocked(Screen *);
extern void func_089A346C(void *);
extern int func_089A3514(void *);
extern void func_089A33B0(void *);
extern int func_089A3370(void *, int *, unsigned);
extern int Sg_GetEntryImage(Screen *, int);

void Sg_RefreshUnlockedList(Screen *screen)
{
    func_0889E138(screen);
    int count = Sg_CountUnlocked(screen) - 1;
    int j;
    for (j = 0; j < count; ++j) {
        func_089A346C(screen->first);
        func_089A346C(screen->second);
    }
    int size = func_089A3514(screen->queue);
    int target = 9 - Sg_CountUnlocked(screen);
    while (size != target) {
        func_089A33B0(screen->queue);
        size = func_089A3514(screen->queue);
    }
    unsigned i;
    for (i = 0; i < 8; ++i) {
        int id = 0;
        if (func_089A3370(screen->queue, &id, i + 1)) {
            const char *part = D_089B9518[i + 1][0];
            int value = Sg_GetEntryImage(screen, id);
            Layout_SetPartNamed(screen->layout, part, value);
        }
    }
}
