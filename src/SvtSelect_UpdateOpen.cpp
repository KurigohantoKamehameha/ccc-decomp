#include "game/layout.h"
#include "game/svt_select.h"

extern "C" {
typedef struct {
    int a, b;
} Pair;

extern Pair D_089BA344[7];
extern char SvtSelect_UpdateMain_method[1];
extern void Layout_Setup(Layout *, int, int, int, void *, int), Layout_SetPartNamed(void *, int, int),
    Layout_PlayMotion(void *, int, int, void *), SvtSelect_SetPhase(void *, int),
    SvtSelect_SetState(void *, char *, void *);
extern int Layout_IsMotionStop(Layout *);

void SvtSelect_UpdateOpen(SvtSelect *s)
{
    switch (s->state.phase) {
    case 0: {
        Layout *layout = &s->layout;
        Layout_Setup(layout, 0x402, 0x400, 0x296, 0, 1);
        unsigned int i = 0;
        Pair *entry = D_089BA344;
        do {
            Layout_SetPartNamed(layout, entry->a, entry->b);
            ++i;
            ++entry;
        } while (i < 7);
        Layout_PlayMotion(layout, 0, 1, 0);
        SvtSelect_SetPhase(&s->state, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&s->layout))
            SvtSelect_SetState(&s->state, SvtSelect_UpdateMain_method, 0);
        break;
    }
}
}
