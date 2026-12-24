#include "game/sg.h"

extern "C" int Sg_UpdateProfile(Sg*, int);
extern "C" int Sg_UpdateSelect(Sg*, int);
extern "C" void Sg_UpdateMain(Sg* p0){ if (!(p0->mode > 0)) { if (!(p0->mode < 0)) { Sg_UpdateSelect(p0, p0->mode); return; } return; } if (!((p0->mode < 2) == 0)) { Sg_UpdateProfile(p0, (p0->mode < 2)); return; } return; }
