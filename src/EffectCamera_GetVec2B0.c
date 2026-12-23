#include "game/vec.h"

struct G { char p[0x2B0]; struct Vec4 f2B0; };
extern struct G *D_08A27468;
struct Vec4 *EffectCamera_GetVec2B0(struct Vec4 *out){ if (out && D_08A27468) { struct Vec4 *s = &D_08A27468->f2B0; out->x = s->x; out->y = s->y; out->z = s->z; out->w = s->w; return out; } return 0; }
