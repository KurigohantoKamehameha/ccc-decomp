#ifndef GAME_LENS_FLARE_FUNCS_H
#define GAME_LENS_FLARE_FUNCS_H

typedef struct LensFlare LensFlare;
typedef struct LensFlareQuad LensFlareQuad;
typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
void LensFlare_Build(void *flare);
int LensFlare_BuildKeys(Vec3 *out, int count, LensFlare *flare, Vec3 *from, Vec3 *to);
void LensFlare_BuildQuads(LensFlareQuad *quads, unsigned int *colors, int count, Vec3 *positions, LensFlare *flare);
void LensFlare_GetEndPoint(Vec3 *out, const Vec3 *point);
#ifdef __cplusplus
}
#endif

#endif
