extern "C" {
#include "game/actor.h"
#include "game/pad.h"
void *memset(void *, int, unsigned);

void Actor_UpdateAi(Actor *);

static inline unsigned char Active(int button)
{
    int active = 0;
    int state = g_Pad.btn[button].pressed;
    if (state == 0 || state == 1) active = true;
    return active;
}

void Actor_UpdateButtons(Actor *actor)
{
    int buttons[9] = {3, 5, 2, 4, 9, 10, 11, 6, 7};
    if ((actor->flags & ACTOR_DEFEATED) || (actor->stateFlags & ACTOR_STATE_NO_INPUT)) {
        memset(actor->buttons, 0, 0x1C);
        return;
    }
    actor->buttons[1] = actor->buttons[0];
    actor->buttons[0] = 0;
    actor->stickX = 0.0f;
    actor->stickY = 0.0f;
    unsigned pressed, released;
    if (actor->flags & ACTOR_USES_AI) {
        Actor_UpdateAi(actor);
        unsigned changed = actor->buttons[0] ^ actor->buttons[1];
        pressed = actor->buttons[0] & changed;
        released = actor->buttons[1] & changed;
    } else {
        for (int i = 0; i < 9; ++i) {
            if (Active(buttons[i])) actor->buttons[0] |= 1u << i;
        }
        actor->stickX = g_Pad.stickX;
        actor->stickY = g_Pad.stickY;
        unsigned changed = actor->buttons[0] ^ actor->buttons[1];
        pressed = actor->buttons[0] & changed;
        released = actor->buttons[1] & changed;
    }
    actor->buttons[2] = pressed;
    actor->buttons[3] = released;
}
}
