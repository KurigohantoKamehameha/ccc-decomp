extern "C" {

#include "game/pad.h"

struct Animation {
    unsigned int flags;
    void *layout;
};

struct Advice {
    char pad00[0x34];
    unsigned char finished;
    char pad35[0x13];
    Animation *animation;
    int state;
    int step;
    unsigned int timer;
};

extern int Pak_PendingCount(void);
extern void Advice_LoadAssets(Advice *);
extern int Mob_Play(Animation *, int, int, int);
extern void Mob_Update(Animation *);
extern void Mob_UpdateParts(void *, int, int, int);

static inline bool Advance()
{
    return g_Pad.btn[9].pressed == 0;
}

void TitleAdvice_Update(Advice *advice)
{
    switch (advice->state) {
    case 0:
        if (Pak_PendingCount()) break;
        Advice_LoadAssets(advice);
        advice->state = 10;
    case 10:
        switch (advice->step) {
        case 10:
            Mob_Play(advice->animation, -1, 0, 0);
            advice->step = 11;
            break;
        case 11:
            if (advice->animation->flags & 2) advice->step = 12;
            break;
        case 12:
            ++advice->timer;
            if (Advance() || advice->timer == 90) {
                Mob_Play(advice->animation, -1, 1, 0);
                advice->step = 13;
            }
            break;
        case 13:
            if (advice->animation->flags & 2) {
                Mob_Play(advice->animation, -1, 2, 0);
                advice->step = 14;
            }
            break;
        case 14:
            if (advice->animation->flags & 2) {
                advice->step = 15;
                advice->timer = 0;
            }
            break;
        case 15:
            ++advice->timer;
            if (Advance() || advice->timer == 90) {
                Mob_Play(advice->animation, -1, 3, 0);
                advice->step = 16;
            }
            break;
        case 16:
            if (advice->animation->flags & 2) {
                advice->finished = 1;
                advice->state = 20;
                return;
            }
            break;
        }
        Mob_Update(advice->animation);
        Mob_UpdateParts(advice->animation->layout, 0, 0, 0);
        break;
    }
}

}
