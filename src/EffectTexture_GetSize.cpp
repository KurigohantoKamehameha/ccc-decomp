#include "game/effect_texture.h"

struct S2;
struct S3;

struct S2 { int f0; };
struct S3 { int f0; };
extern "C" void EffectTexture_GetSize(EffectTexture* p0, S2* p1, S3* p2){ if (p0 == 0) { return; } if (p1 == 0) { return; } if (p2 == 0) { return; } p1->f0 = p0->width; p2->f0 = p0->height; return; }
