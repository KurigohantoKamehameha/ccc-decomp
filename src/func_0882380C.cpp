extern "C" {
#include "game/pad.h"
void *memset(void *, int, unsigned);

struct Input {
    unsigned current, previous, pressed, released;
    int f10;
    float x, y;
};

struct Controller {
    char pad00[0x1C];
    unsigned flags;
    char pad20[0x20];
    unsigned state;
    char pad44[0x240 - 0x44];
    Input input;
};

void func_0882AADC(Controller *);

static inline unsigned char Active(int button)
{
    int active = 0;
    int state = g_Pad.btn[button].pressed;
    if (state == 0 || state == 1) active = true;
    return active;
}

void func_0882380C(Controller *controller)
{
    int buttons[9] = {3, 5, 2, 4, 9, 10, 11, 6, 7};
    if ((controller->flags & 0x80) || (controller->state & 0x800)) {
        memset(&controller->input, 0, sizeof(Input));
        return;
    }
    controller->input.previous = controller->input.current;
    controller->input.current = 0;
    controller->input.x = 0.0f;
    controller->input.y = 0.0f;
    unsigned pressed, released;
    if (controller->flags & 0x800000) {
        func_0882AADC(controller);
        unsigned changed = controller->input.current ^ controller->input.previous;
        pressed = controller->input.current & changed;
        released = controller->input.previous & changed;
    } else {
        for (int i = 0; i < 9; ++i) {
            if (Active(buttons[i])) controller->input.current |= 1u << i;
        }
        controller->input.x = g_Pad.stickX;
        controller->input.y = g_Pad.stickY;
        unsigned changed = controller->input.current ^ controller->input.previous;
        pressed = controller->input.current & changed;
        released = controller->input.previous & changed;
    }
    controller->input.pressed = pressed;
    controller->input.released = released;
}
}
