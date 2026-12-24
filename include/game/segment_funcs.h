#ifndef GAME_SEGMENT_FUNCS_H
#define GAME_SEGMENT_FUNCS_H

typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
int Segment_ClosestPoint(Vec3WA *out, const Vec3WA *a, const Vec3WA *b, const Vec3WA *p);
#ifdef __cplusplus
}
#endif

#endif
