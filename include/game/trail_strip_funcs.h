#ifndef GAME_TRAIL_STRIP_FUNCS_H
#define GAME_TRAIL_STRIP_FUNCS_H

struct TrailStrip;
struct Vec3W;
struct Vec3WA;

extern "C" {
void TrailStrip_AddPoint(TrailStrip *trailStrip, const Vec3W *v);
void TrailStrip_Draw(TrailStrip *trailStrip);
void TrailStrip_DrawNow(void *a);
void TrailStrip_DrawQuads(const Vec3WA *pts, int n, int idx, int mask, int c1, int c2, float w);
}

#endif
