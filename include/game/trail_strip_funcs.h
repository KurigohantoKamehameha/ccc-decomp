#ifndef GAME_TRAIL_STRIP_FUNCS_H
#define GAME_TRAIL_STRIP_FUNCS_H

typedef struct TrailStrip TrailStrip;
typedef struct TrailStripView TrailStripView;
typedef struct Vec3W Vec3W;
typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
void TrailStrip_AddPoint(TrailStrip *trailStrip, const Vec3W *v);
TrailStripView *TrailStrip_Create(float a, TrailStripView *t, Vec3WA *src, int c, int d);
void TrailStrip_Draw(TrailStrip *trailStrip);
void TrailStrip_DrawNow(void *a);
void TrailStrip_DrawQuads(const Vec3WA *pts, int n, int idx, int mask, int c1, int c2, float w);
#ifdef __cplusplus
}
#endif

#endif
