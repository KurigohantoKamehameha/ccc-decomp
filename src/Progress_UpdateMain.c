#include "game/funcs.h"
#include "game/layout.h"
void Layout_PlayMotion(Layout *, int, unsigned char, unsigned char);
void Layout_ClearFlags(Layout *, unsigned int);

typedef struct {
    char pad00[0x10];
    int step;
} AssetSequence;

typedef struct StateHandler StateHandler;

typedef struct {
    char pad00[0x50];
    Layout layout;
    AssetSequence sequence;
    char padC4[4];
    int mode;
} Menu;

extern unsigned int g_LayoutHidden;
extern int Layout_IsMotionStop(Layout *);
extern int Layout_GetFrame(Layout *);
extern void Progress_SetPhase(AssetSequence *, int);
extern void Progress_SetState(AssetSequence *, const StateHandler *, unsigned char);
extern const StateHandler Progress_Unload_method;
extern int Progress_GetInMotion(Menu *);
extern int Progress_GetNextMotion(Menu *);

void Progress_UpdateMain(Menu *menu)
{
    switch (menu->sequence.step) {
    case 0: {
        Layout *layout = &menu->layout;
        int motion = Progress_GetInMotion(menu);
        Layout_PlayMotion(layout, motion, 1, 0);
        Layout_ClearFlags(layout, g_LayoutHidden);
        Progress_SetPhase(&menu->sequence, 1);
        break;
    }
    case 1: {
        if (Layout_IsMotionStop(&menu->layout)) {
            Progress_SetPhase(&menu->sequence, 2);
        }
        break;
    }
    case 2: {
        int motion = Progress_GetNextMotion(menu);
        AssetSequence *sequence = &menu->sequence;
        if (motion >= 0) {
            Layout_PlayMotion(&menu->layout, motion, 1, 0);
            Progress_SetPhase(sequence, 3);
        } else {
            Progress_SetPhase(sequence, 4);
        }
        break;
    }
    case 3: {
        Layout *layout = &menu->layout;
        if (menu->mode == 3) {
            int frame = Layout_GetFrame(layout);
            if (frame == 1 || frame == 0x1A) {
                Se_Play(0x16);
            }
        }
        if (Layout_IsMotionStop(layout)) {
            Progress_SetPhase(&menu->sequence, 4);
        }
        break;
    }
    case 4:
        Progress_SetState(&menu->sequence, &Progress_Unload_method, 0);
        break;
    }
}
