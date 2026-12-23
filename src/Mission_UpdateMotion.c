#include "game/layout.h"

typedef struct {
    char pad00[0x10];
    int step;
} Sequence;

typedef struct StateHandler StateHandler;

extern void Layout_Setup(Layout *, int, int, int, unsigned char, unsigned char);
extern int Layout_IsMotionStop(Layout *);
extern void Layout_SetPartNamed(Layout *, const char *, int);

typedef struct {
    char pad00[0x50];
    Layout layout;
    Sequence sequence;
    char padC4[4];
    int mode;
} Menu;

extern const char D_089B7DA4[1];
extern const char D_089B7DAC[1];
extern const StateHandler D_089B7D30;
extern void func_089A1AB4(Sequence *, int);
extern void func_089A1A74(Sequence *, const StateHandler *, unsigned char);

void Mission_UpdateMotion(Menu *menu)
{
    switch (menu->sequence.step) {
    case 0: {
        Layout *layout = &menu->layout;
        Layout_Setup(layout, 0x43E, 0x43E, 0x272, 1, 1);
        Layout_SetPartNamed(layout, D_089B7DA4, 0x134000C);
        if (menu->mode == 1) {
            Layout_SetPartNamed(layout, D_089B7DAC, 0x2720006);
        }
        Layout_PlayMotion(layout, 0, 1, 0);
        func_089A1AB4(&menu->sequence, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&menu->layout) == 1) {
            func_089A1AB4(&menu->sequence, 2);
        }
        break;
    case 2:
        func_089A1A74(&menu->sequence, &D_089B7D30, 0);
        break;
    }
}
