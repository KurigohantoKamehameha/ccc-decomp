#include "game/effect_model.h"

struct S2;

struct S2 { char pad0[0x110]; float f110; char pad114[0x3C]; float f150; char pad154[0x64]; float f1B8; };
extern "C" void EffectModel_SetSpeed(EffectModel* p0, float x0){ if (p0 == 0) { return; } ((S2 *)p0->model)->f110 = (x0 * 2.0f); ((S2 *)p0->model)->f150 = (x0 * 2.0f); ((S2 *)p0->model)->f1B8 = (x0 * 2.0f); return; }
