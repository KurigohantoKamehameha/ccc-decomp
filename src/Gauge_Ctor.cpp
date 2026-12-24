#include "game/gauge.h"

extern "C" Gauge* Gauge_Ctor(Gauge* p0){ p0->x = 0.0f; p0->y = 0.0f; p0->width = 1.0f; p0->height = 1.0f; p0->rate = 1.0f; p0->image = -1; p0->layer = 0; p0->priority = 0; p0->color = -1; return p0; }
