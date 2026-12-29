#ifndef GAME_CAM_ANIM_FUNCS_H
#define GAME_CAM_ANIM_FUNCS_H

#include "game/bool.h"

typedef struct CamAnim CamAnim;
typedef struct Camera Camera;
typedef struct CamTrack CamTrack;
typedef struct Vec3 Vec3;
typedef struct Vec3WA Vec3WA;

#ifdef __cplusplus
extern "C" {
#endif
void CamAnim_Relocate(CamAnim *camAnim);
void CamAnim_SampleAngles(Vec3 *out, CamTrack *camTrack, float t);
float CamAnim_SampleFocalLength(CamTrack *camTrack, float time);
void CamAnim_SamplePosition(Vec3 *out, CamTrack *camTrack, float t);
#ifdef __cplusplus
void CamAnim_Apply(CamAnim *anim, Camera *view, float *time, Vec3WA *origin, bool loop, float angle);
}
#endif

#endif
