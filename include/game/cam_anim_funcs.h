#ifndef GAME_CAM_ANIM_FUNCS_H
#define GAME_CAM_ANIM_FUNCS_H

struct CamTrack;
struct Vec3;

extern "C" {
void CamAnim_SampleAngles(Vec3 *out, CamTrack *camTrack, float t);
float CamAnim_SampleFocalLength(CamTrack *camTrack, float x);
void CamAnim_SamplePosition(Vec3 *out, CamTrack *camTrack, float t);
}

#endif
