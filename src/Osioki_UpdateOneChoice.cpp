#include "game/layout_funcs.h"

extern "C" {
typedef struct Selection
{
    int first;
    int second;
    unsigned char enabled;
    unsigned char kind;
} Selection;

typedef struct Property
{
    char pad00[0x10];
    int step;
    Selection current;
} Property;

typedef struct Screen
{
    char pad00[0xB0];
    Layout front;
    Layout overlay;
    Layout background;
    char pad1D0[0x12C];
    Property property;
    char pad31C[0x608];
    void *firstObject;
} Screen;

extern unsigned int g_LayoutHidden;
extern int g_OsiokiChoice;
extern int Layout_IsMotionStop(Layout *);
extern void Layout_TryPlayMotion(Layout *, int, unsigned char, unsigned char);
extern void Osioki_SetPhase(Property *, int);
extern void Osioki_SetParam(Property *, const Selection *);
extern int MenuInput_IsCirclePressed(int);
extern void Osioki_PlayEffect(void *);
extern void Osioki_ToggleLayoutFlags(Screen *, int);

void Osioki_UpdateOneChoice(Screen *screen)
{
    struct {
        Selection selection;
        Layout *volatile front;
    } local;

    switch (screen->property.step) {
    case 0: {
        if (!Layout_IsMotionStop(&screen->background)) {
            break;
        }
        Layout *front = &screen->front;
        local.front = front;
        int ready = Layout_IsMotionStop(front);
        front = local.front;
        if (!ready) {
            break;
        }
        Layout_TryPlayMotion(front, 0, 0, 0);
        Layout_TryPlayMotion(&screen->overlay, 10, 0, 0);
        Osioki_SetPhase(&screen->property, 1);
        break;
    }
    case 1: {
        if (!MenuInput_IsCirclePressed(0x223)) {
            break;
        }
        Layout_PlayMotion(&screen->front, 4, 0, 0);
        g_OsiokiChoice = 0;
        Osioki_SetPhase(&screen->property, 2);
        Osioki_PlayEffect(screen->firstObject);
        break;
    }
    case 2: {
        Layout *front = &screen->front;
        local.front = front;
        int ready = Layout_IsMotionStop(front);
        front = local.front;
        if (!ready) {
            break;
        }
        Layout_SetFlags(front, g_LayoutHidden);
        Osioki_ToggleLayoutFlags(screen, 0);
        local.selection.first = screen->property.current.first;
        local.selection.second = screen->property.current.second;
        local.selection.kind = screen->property.current.kind;
        local.selection.enabled = 1;
        Property *property = &screen->property;
        Osioki_SetParam(property, &local.selection);
        Osioki_SetPhase(property, 3);
        break;
    }
    }
}
}
