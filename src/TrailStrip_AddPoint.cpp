#include "game/vec.h"

struct Ring { Vec3W buf[32]; int idx; int pad[3]; int count; };
extern "C" void TrailStrip_AddPoint(Ring* r, const Vec3W* v){ r->buf[r->idx] = *v; r->idx++; r->idx &= 0x1F; r->count++; if (r->count > 32) r->count = 32; }
