#include "game/sg.h"

extern "C" int Sg_UpdateProfile(Sg *, int);
extern "C" int Sg_UpdateSelect(Sg *, int);

extern "C" void Sg_UpdateMain(Sg *sg)
{
    if (!(sg->mode > 0)) {
        if (!(sg->mode < 0)) {
            Sg_UpdateSelect(sg, sg->mode);
            return;
        }
        return;
    }
    if (!((sg->mode < 2) == 0)) {
        Sg_UpdateProfile(sg, (sg->mode < 2));
        return;
    }
}
