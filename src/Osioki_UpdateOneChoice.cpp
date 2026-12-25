#include "game/layout_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/osioki_funcs.h"
#include "game/layout_globals.h"
#include "game/osioki_globals.h"

extern "C" {
typedef struct Selection {
    int first;
    int second;
    unsigned char enabled;
    unsigned char kind;
} Selection;

typedef struct Property {
    char pad00[0x10];
    int step;
    Selection current;
} Property;

typedef struct Screen {
    char pad00[0xB0];
    Layout front;
    Layout overlay;
    Layout background;
    char pad1D0[0x12C];
    Property property;
    char pad31C[0x608];
    void *firstObject;
} Screen;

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
        Osioki_SetPhase((ScreenState *)&screen->property, 1);
        break;
    }
    case 1: {
        if (!MenuInput_IsCirclePressed(0x223)) {
            break;
        }
        Layout_PlayMotion(&screen->front, 4, 0, 0);
        g_OsiokiChoice = 0;
        Osioki_SetPhase((ScreenState *)&screen->property, 2);
        Osioki_PlayEffect((int)screen->firstObject);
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
        Osioki_ToggleLayoutFlags((Osioki *)screen, 0);
        local.selection.first = screen->property.current.first;
        local.selection.second = screen->property.current.second;
        local.selection.kind = screen->property.current.kind;
        local.selection.enabled = 1;
        Property *property = &screen->property;
        Osioki_SetParam((OsiokiProperty *)property, (const OsiokiValue *)&local.selection);
        Osioki_SetPhase((ScreenState *)property, 3);
        break;
    }
    }
}
}
