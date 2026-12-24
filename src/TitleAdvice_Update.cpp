extern "C" {

#include "game/pad.h"
#include "game/title_advice.h"

struct Animation {
    unsigned int flags;
    void *layout;
};

extern int Pak_PendingCount(void);
extern void Advice_LoadAssets(TitleAdvice *);
extern int Mob_Play(Animation *, int, int, int);
extern void Mob_Update(Animation *);
extern void Mob_UpdateParts(void *, int, int, int);

static inline bool Advance()
{
    return g_Pad.btn[9].pressed == 0;
}

void TitleAdvice_Update(TitleAdvice *advice)
{
    switch (advice->state) {
    case 0:
        if (Pak_PendingCount())
            break;
        Advice_LoadAssets(advice);
        advice->state = 10;
    case 10:
        switch (advice->step) {
        case 10:
            Mob_Play(((Animation *)advice->mob), -1, 0, 0);
            advice->step = 11;
            break;
        case 11:
            if (((Animation *)advice->mob)->flags & 2)
                advice->step = 12;
            break;
        case 12:
            ++advice->stepFrames;
            if (Advance() || advice->stepFrames == 90) {
                Mob_Play(((Animation *)advice->mob), -1, 1, 0);
                advice->step = 13;
            }
            break;
        case 13:
            if (((Animation *)advice->mob)->flags & 2) {
                Mob_Play(((Animation *)advice->mob), -1, 2, 0);
                advice->step = 14;
            }
            break;
        case 14:
            if (((Animation *)advice->mob)->flags & 2) {
                advice->step = 15;
                advice->stepFrames = 0;
            }
            break;
        case 15:
            ++advice->stepFrames;
            if (Advance() || advice->stepFrames == 90) {
                Mob_Play(((Animation *)advice->mob), -1, 3, 0);
                advice->step = 16;
            }
            break;
        case 16:
            if (((Animation *)advice->mob)->flags & 2) {
                advice->done = 1;
                advice->state = 20;
                return;
            }
            break;
        }
        Mob_Update(((Animation *)advice->mob));
        Mob_UpdateParts(((Animation *)advice->mob)->layout, 0, 0, 0);
        break;
    }
}
}
