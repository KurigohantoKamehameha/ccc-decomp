#ifndef GAME_GAUGE_FUNCS_H
#define GAME_GAUGE_FUNCS_H

struct Gauge;
struct Pos2W;
struct Vec2A;
struct Vec2W;

extern "C" {
Gauge *Gauge_Ctor(Gauge *gauge);
void Gauge_Draw(Gauge *gauge);
void Gauge_Dtor(int p0, int p1);
void Gauge_Release(void *arg0);
void Gauge_SetColor(Gauge *gauge, int color);
void Gauge_SetImage(Gauge *gauge, int image);
void Gauge_SetPos(Gauge *gauge, const Pos2W *pos2W);
void Gauge_SetRate(Gauge *gauge, float v);
void Gauge_Setup(Gauge *gauge, const Vec2W *v, Vec2A *src, int a, int layer, int priority, float f);
}

#endif
