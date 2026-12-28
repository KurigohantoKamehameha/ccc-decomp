#ifndef GAME_TRAIL_STRIP_FUNCS_H
#define GAME_TRAIL_STRIP_FUNCS_H

typedef struct TrailStrip TrailStrip;
typedef struct TrailStripView TrailStripView;
typedef struct Vec3W Vec3W;
typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
void TrailStrip_AddPoint(TrailStrip *trailStrip, const Vec3W *point);
TrailStripView *TrailStrip_Create(float width, TrailStripView *trailStrip, Vec3WA *point, int color, int edgeColor);
void TrailStrip_Draw(TrailStrip *trailStrip);
void TrailStrip_DrawNow(void *trailStrip);
void TrailStrip_DrawQuads(const Vec3WA *points, int count, int index, int mask, int color, int edgeColor, float width);
#ifdef __cplusplus
}
#endif

#endif
