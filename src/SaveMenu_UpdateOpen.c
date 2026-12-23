#include "game/layout.h"
typedef struct {
    char pad[0x50];
    Layout layout;
    char padB0[0x60];
    char data[0x3C];
    char sequence[0x10];
    int step;
    char pad160[0x140];
    int mode;
} SaveMenu;
extern int Layout_IsMotionStop(Layout *);
extern void func_088BAA7C(void *);
extern void func_089A2DD0(void *, const char *, int);
extern void func_089A2E10(void *, int);
extern const char D_089B8EC8[1];

void SaveMenu_UpdateOpen(SaveMenu *menu)
{
    switch (menu->step) {
    case 0:
        Layout_PlayMotion(&menu->layout, 3, 1, 0);
        if (menu->mode == 4) {
            func_088BAA7C(menu->data);
        }
        func_089A2E10(menu->sequence, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&menu->layout)) {
            func_089A2DD0(menu->sequence, D_089B8EC8, 0);
        }
        break;
    }
}
