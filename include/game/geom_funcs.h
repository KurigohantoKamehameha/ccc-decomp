#ifndef GAME_GEOM_FUNCS_H
#define GAME_GEOM_FUNCS_H

typedef struct Vec3Copy Vec3Copy;
typedef struct Vec3WA Vec3WA;
typedef struct Vec4 Vec4;
typedef struct Vec4A Vec4A;

#ifdef __cplusplus
extern "C" {
#endif
int Geom_SegmentVsPolygon(Vec3Copy *out, const Vec3WA *a, const Vec3WA *b, const Vec3WA *tri, const Vec3WA *n, int cnt);
int Geom_SphereVsFrustumFace(Vec3Copy *out, const Vec3WA *a, const Vec3WA *tri, Vec3WA *n, float radius, int num);
int Geom_SphereVsPolygon(Vec4A *out, const Vec3WA *c, const Vec3WA *tri, Vec3WA *n, int num, int flag, float rad);
int Geom_SphereVsSegment(Vec4 *out, const Vec3WA *a, const Vec3WA *b, const Vec3WA *p, float r0, float r1);
#ifdef __cplusplus
}
#endif

#endif
