extern "C" {
#include "game/layout.h"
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
extern unsigned int D_08A29338;
extern int D_08A28D20;
extern int Layout_IsMotionEnd(Layout *);
extern void Layout_TryPlayMotion(Layout *, int, unsigned char, unsigned char);
extern void func_089A2B88(SelectionProperty *, int);
extern void func_089A2B90(SelectionProperty *, const Selection *);
extern int func_088BB204(int);
extern void func_08897A30(void *);
extern void Osioki_ToggleLayoutFlags(SelectionScreen *, int);
extern int func_088BAF50(Selection *, int, int);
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

}

extern "C" void func_0889A0BC(SelectionScreen *screen)
{
    switch (screen->property.phase) {
    case 0: {
        if (!Layout_IsMotionEnd(&screen->background)) {
            break;
        }
        Layout *front = &screen->front;
        if (!Layout_IsMotionEnd(front)) {
            break;
        }
        Layout_TryPlayMotion(&screen->overlay, 10, 0, 0);
        Layout_TryPlayMotion(front, 1, 0, 0);
        func_089A2B88(&screen->property, 1);
        break;
    }
    case 1: {
        if (func_088BB204(0x223)) {
            Layout_PlayMotion(&screen->front, 5, 0, 0);
            Selection *value = &screen->property.current;
            D_08A28D20 = value->index;
            func_089A2B88(&screen->property, 2);
            switch (value->index) {
            case 0:
                func_08897A30(screen->firstObject);
                break;
            case 1:
                func_08897A30(screen->secondObject);
                break;
            }
        } else {
            Selection value;
            value.index = screen->property.current.index;
            value.second = screen->property.current.second;
            value.enabled = screen->property.current.enabled;
            value.kind = screen->property.current.kind;
            if (func_088BAF50(&value, 1, 0)) {
                func_089A2B90(&screen->property, &value);
            }
        }
        break;
    }
    case 2: {
        Layout *front = &screen->front;
        if (!Layout_IsMotionEnd(front)) {
            break;
        }
        Layout_SetFlags(front, D_08A29338);
        Osioki_ToggleLayoutFlags(screen, 0);
        TransitionSelection next(screen->property.current);
        next.selection.enabled = 1;
        SelectionProperty *property = &screen->property;
        func_089A2B90(property, &next.selection);
        func_089A2B88(property, 3);
        break;
    }
    }
}
