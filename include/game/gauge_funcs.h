#ifndef GAME_GAUGE_FUNCS_H
#define GAME_GAUGE_FUNCS_H

#include "game/addr.h"

typedef struct Gauge Gauge;
typedef struct Pos2W Pos2W;
typedef struct Vec2A Vec2A;
typedef struct Vec2W Vec2W;

#ifdef __cplusplus
extern "C" {
#endif
Gauge *Gauge_Ctor(Gauge *gauge);
void Gauge_Draw(Gauge *gauge);
void Gauge_Dtor(Addr gauge, int mode);
void Gauge_Release(void *unused);
void Gauge_SetColor(Gauge *gauge, int color);
void Gauge_SetImage(Gauge *gauge, Addr image);
void Gauge_SetPos(Gauge *gauge, const Pos2W *pos2W);
void Gauge_SetRate(Gauge *gauge, float v);
void Gauge_Setup(Gauge *gauge, const Vec2W *v, Vec2A *pos, Addr image, int layer, int priority, float rate);
#ifdef __cplusplus
}
#endif

#endif
