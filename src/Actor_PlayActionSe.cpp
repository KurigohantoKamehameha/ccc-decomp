#include "game/actor.h"
#include "game/rng.h"

extern "C" int rand(void);

namespace {


}


extern "C" int CharaSound_PlaySe(int, int, int, int, int);

extern "C" void Actor_PlayActionSe(Actor *actor, int type)
{
    int cue = -1;
    switch (type) {
    case 0: {
        Rng random;
        int roll = random.Next() % 100;
        if (roll < 33) {
            cue = 16;
        } else if (roll < 66) {
            cue = 17;
        } else {
            cue = 18;
        }
        break;
    }
    case 1:
        cue = 19;
        break;
    case 2: {
        Rng random;
        int roll = random.Next() % 100;
        if (roll < 33) {
            cue = 13;
        } else if (roll < 66) {
            cue = 14;
        } else {
            cue = 15;
        }
        break;
    }
    }
    if (cue != -1) {
        CharaSound_PlaySe(actor->id, cue, 0, 0x7F, 0x40);
    }
}
