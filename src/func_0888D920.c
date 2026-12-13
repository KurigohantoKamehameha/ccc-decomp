#include "game/layout.h"

typedef struct {
    char pad00[0x10];
    int step;
} Sequence;

typedef struct StateHandler StateHandler;

extern void func_088B67B0(Layout *, int, int, int, unsigned char, unsigned char);
extern int func_088B6C88(Layout *);
extern void func_088B6F70(Layout *, const char *, int);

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

void func_0888D920(Menu *menu)
{
    switch (menu->sequence.step) {
    case 0: {
        Layout *layout = &menu->layout;
        func_088B67B0(layout, 0x43E, 0x43E, 0x272, 1, 1);
        func_088B6F70(layout, D_089B7DA4, 0x134000C);
        if (menu->mode == 1) {
            func_088B6F70(layout, D_089B7DAC, 0x2720006);
        }
        Layout_PlayMotion(layout, 0, 1, 0);
        func_089A1AB4(&menu->sequence, 1);
        break;
    }
    case 1:
        if (func_088B6C88(&menu->layout) == 1) {
            func_089A1AB4(&menu->sequence, 2);
        }
        break;
    case 2:
        func_089A1A74(&menu->sequence, &D_089B7D30, 0);
        break;
    }
}
