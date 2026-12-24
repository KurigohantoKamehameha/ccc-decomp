extern "C" {
#include "game/layout_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/osioki_funcs.h"
}

struct Selection {
    int index;
    int second;
    unsigned char enabled;
    unsigned char kind;
};

struct SelectionProperty {
    char pad00[0x10];
    int phase;
    Selection current;
};

struct SelectionScreen {
    char pad00[0xB0];
    Layout front;
    Layout overlay;
    Layout background;
    char pad1D0[0x12C];
    SelectionProperty property;
    char pad31C[0x608];
    void *firstObject;
    void *secondObject;
};

extern "C" {
extern unsigned int g_LayoutHidden;
extern int g_OsiokiChoice;
}

namespace {

struct TransitionSelection {
    Selection selection;

    explicit TransitionSelection(const Selection &selected)
    {
        selection.index = selected.index;
        selection.second = selected.second;
        selection.kind = selected.kind;
    }
};

} // namespace

void Osioki_UpdateTwoChoices(SelectionScreen *screen)
{
    switch (screen->property.phase) {
    case 0: {
        if (!Layout_IsMotionStop(&screen->background)) {
            break;
        }
        if (!Layout_IsMotionStop(&screen->front)) {
            break;
        }
        Layout_TryPlayMotion(&screen->overlay, 10, 0, 0);
        Layout_TryPlayMotion(&screen->front, 1, 0, 0);
        Osioki_SetPhase((ScreenState *)&screen->property, 1);
        break;
    }
    case 1: {
        if (MenuInput_IsCirclePressed(0x223)) {
            Layout_PlayMotion(&screen->front, 5, 0, 0);
            Selection *value = &screen->property.current;
            g_OsiokiChoice = value->index;
            Osioki_SetPhase((ScreenState *)&screen->property, 2);
            switch (value->index) {
            case 0:
                Osioki_PlayEffect((int)screen->firstObject);
                break;
            case 1:
                Osioki_PlayEffect((int)screen->secondObject);
                break;
            }
        } else {
            Selection value;
            value.index = screen->property.current.index;
            value.second = screen->property.current.second;
            value.enabled = screen->property.current.enabled;
            value.kind = screen->property.current.kind;
            if (MenuInput_SelectUpDownWrap(&value, 1, 0)) {
                Osioki_SetParam((OsiokiProperty *)&screen->property, (const OsiokiValue *)&value);
            }
        }
        break;
    }
    case 2: {
        if (!Layout_IsMotionStop(&screen->front)) {
            break;
        }
        Layout_SetFlags(&screen->front, g_LayoutHidden);
        Osioki_ToggleLayoutFlags((Osioki *)screen, 0);
        TransitionSelection next(screen->property.current);
        next.selection.enabled = 1;
        SelectionProperty *property = &screen->property;
        Osioki_SetParam((OsiokiProperty *)property, (const OsiokiValue *)&next.selection);
        Osioki_SetPhase((ScreenState *)property, 3);
        break;
    }
    }
}
