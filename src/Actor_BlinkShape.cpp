#include "game/actor.h"

extern "C" int rand(void);
struct Random {
    unsigned int state;
    Random() : state(rand()) {}
    unsigned short Next() { state = state * 0x343FDu + 0x269EC3u; return (state >> 16) & 0x7FFF; }
};

extern "C" {
int Blink_GetRandomWait(Actor *);
int Blink_ShouldRepeat(Actor *);
void Actor_UpdateHiShape(Actor *, int);
void Actor_BlinkShape(Actor *actor)
{
    int shape = 0;
    if (actor->settings->flags & 0x10000) {
        switch ((unsigned int)actor->hiMode) {
        case 0:
            switch (actor->hiStep) {
            case 0:
                shape = 0;
                actor->hiWait = Blink_GetRandomWait(actor);
                actor->hiStep++;
                break;
            case 1:
                shape = 0;
                if (--actor->hiWait <= 0) {
                    actor->hiWait = 2;
                    actor->hiStep++;
                }
                break;
            case 2:
                shape = 1;
                if (--actor->hiWait <= 0) {
                    if (Blink_ShouldRepeat(actor)) {
                        actor->hiStep = 3;
                        actor->hiAgain = 1;
                    } else {
                        actor->hiAgain = 0;
                        actor->hiStep = 0;
                    }
                }
                break;
            case 3:
                shape = 0;
                Random r;
                actor->hiWait = r.Next() % 5 + 5;
                actor->hiStep = 1;
                break;
            }
            break;
        case 1:
            shape = 1;
            break;
        case 2:
            shape = 0;
            break;
        case 3:
            shape = 1;
            break;
        case 4:
            shape = 2;
            break;
        }
        if (shape == 1 || shape == 2)
            Actor_UpdateHiShape(actor, 0);
        else
            Actor_UpdateHiShape(actor, 1);
        actor->hiShape = shape;
    }
}
}
