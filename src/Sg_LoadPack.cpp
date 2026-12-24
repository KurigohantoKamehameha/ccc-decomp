#include "game/sg.h"

struct PMF { short d; short i; void *f; };

extern "C" char s_pack_sg[1];
extern "C" struct PMF Sg_LoadAssets_method;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void Sg_SetPhase(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void Sg_SetState(void *, const struct PMF *, bool);
extern "C" void Sg_LoadPack(struct Sg *sg)
{
    switch (sg->state.phase) {
    case 0:
        Pak_Request(s_pack_sg, 0, -1, 0, 0);
        Sg_SetPhase(((char *)&sg->state), 1);
        break;
    case 1:
        if (!Pak_PendingCount()) Sg_SetState(((char *)&sg->state), &Sg_LoadAssets_method, false);
        break;
    }
}
