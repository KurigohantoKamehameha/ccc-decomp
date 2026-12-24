#include "game/pad.h"
#include "game/install_notice.h"
extern "C" void Se_Play(int);
extern "C" void InstallNotice_Close(InstallNotice *);

inline bool Idle()
{
    return g_Pad.btn[9].pressed == 0;
}

extern "C" void InstallNotice_Update(InstallNotice *o)
{
    switch (o->state) {
    case 0:
        break;
    case 1:
        o->state = 2;
        break;
    case 2:
        if (Idle()) {
            Se_Play(3);
            o->state = 3;
        }
        break;
    case 3:
        InstallNotice_Close(o);
        break;
    }
}
