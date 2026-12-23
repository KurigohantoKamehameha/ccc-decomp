#include "game/layout.h"

typedef struct {
    char pad00[0x10];
    int step;
} AssetSequence;

typedef struct StateHandler StateHandler;

typedef struct {
    char pad00[0x50];
    Layout layout;
    AssetSequence sequence;

} Menu;

extern unsigned int D_08A29338;
extern int Layout_IsMotionStop(Layout *);
extern int func_088B6CEC(Layout *);
extern void func_089A0218(AssetSequence *, int);
extern void func_089A01D8(AssetSequence *, const StateHandler *, unsigned char);
extern const StateHandler D_089B2BD0;

void func_08871BF0(Menu *menu)
{
    switch (menu->sequence.step) {
    case 0: {
        Layout *layout = &menu->layout;
        Layout_PlayMotion(layout, 0, 1, 0);
        Layout_ClearFlags(layout, D_08A29338);
        func_089A0218(&menu->sequence, 1);
        break;
    }
    case 1: {
        Layout *layout = &menu->layout;
        func_088B6CEC(layout);
        if (Layout_IsMotionStop(layout)) {
            func_089A0218(&menu->sequence, 2);
        }
        break;
    }
    case 2:
        func_089A01D8(&menu->sequence, &D_089B2BD0, 0);
        break;
    }
}
