#ifndef GAME_SEGMENT_FUNCS_H
#define GAME_SEGMENT_FUNCS_H

struct Vec3WA;

extern "C" {
int Segment_ClosestPoint(Vec3WA *out, const Vec3WA *a, const Vec3WA *b, const Vec3WA *p);
}

#endif
