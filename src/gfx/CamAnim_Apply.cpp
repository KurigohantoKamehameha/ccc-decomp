#include "game/vec_copy.h"
#include "game/vec.h"
#include "game/cam_track.h"
#include "game/cam_anim_funcs.h"
#include "game/libc_funcs.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/vec_ops.h"

using namespace vec_ops_plain;

struct CamAnimView {
    int flags;
    int p4[4];
    float fov;
    int p18[2];
    Vec3WA pos;
    Vec3WA look;
    int p40[4];
    float roll;
};

void CamAnim_Apply(CamAnim *anim, CamAnimView *view, float *time, Vec3WA *origin, bool loop, float angle)
{
    Vec3WA p, s, d, n, base, up, dir, rel;
    Vec3WA *pup = &up;
    float length = (float)anim->length;
    if (loop) {
        if (length < *time)
            *time = 0.0f;
    } else {
        if (length < *time)
            *time = length;
    }
    CamAnim_SamplePosition((Vec3 *)&p, anim->position, *time);
    base = p;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    CamAnim_SamplePosition((Vec3 *)&d, anim->look, *time);
    Add(s, d, *origin);
    Add(p, s, base);
    view->pos = p;
    Sub(d, view->pos, *origin);
    rel = d;
    Vec3_RotateAxis((Vec3W *)&d, (Vec3W *)&rel, (Vec3W *)&up, angle);
    dir = d;
    Normalize(n, dir);
    Vec3WA *pn = &n;
    Scale(s, *pn, Length(rel));
    Add(d, *origin, s);
    view->pos = d;
    if (anim->flags & 2) {
        Vec3WA q, u, angles;
        Mat44A matrix;
        Vec4A transformed, f;
        Vec3WA v;
        CamAnim_SampleAngles((Vec3 *)&angles, anim->rotation, *time);
        Vfpu_Mat4Identity(&matrix);
        sceVfpuMatrix4RotX(&matrix, &matrix, angles.x * 0.017453292f);
        sceVfpuMatrix4RotY(&matrix, &matrix, angles.y * 0.017453292f);
        sceVfpuMatrix4RotZ(&matrix, &matrix, angles.z * 0.017453292f);
        float negDistance = -Length(rel);
        f.x = 0.0f;
        f.y = 0.0f;
        f.z = negDistance;
        f.w = 0.0f;
        Vec4A *pf = &f;
        Vfpu_Mat4TransformVec4(&transformed, &matrix, pf);
        float x = transformed.x, y = transformed.y, z = transformed.z;
        v.x = x;
        v.y = y;
        v.z = z;
        Vec3WA *pv = &v;
        Vec3_RotateAxis((Vec3W *)&q, (Vec3W *)pv, (Vec3W *)&up, angle);
        dir = q;
        Normalize(u, dir);
        Vec3WA *pu = &u;
        Add(q, view->pos, *pu);
        view->look = q;
    } else {
        Vec3WA q, u, v, w;
        Vec3WA *pq = &q;
        CamAnim_SamplePosition((Vec3 *)&v, anim->rotation, *time);
        Add(u, v, *origin);
        Add(q, u, base);
        view->look = q;
        Sub(v, view->look, *origin);
        rel = v;
        Vec3_RotateAxis((Vec3W *)&v, (Vec3W *)&rel, (Vec3W *)&up, angle);
        dir = v;
        Normalize(w, dir);
        Vec3WA *pw = &w;
        Scale(u, *pw, Length(rel));
        Add(v, *origin, u);
        view->look = v;
    }
    {
        float aspect = 1.7647059f;
        float focalLength = CamAnim_SampleFocalLength(&anim->fov, *time);
        focalLength = atanf(35.991871f / (focalLength * 2.0f)) * 2.0f;
        view->fov = atanf(tanf(focalLength * 0.5f) / aspect) * 2.0f;
    }
    if (anim->flags & 2) {
        Vec3WA angles;
        CamAnim_SampleAngles((Vec3 *)&angles, anim->rotation, *time);
        view->roll = -angles.z;
    } else {
        view->roll = -CamAnim_SampleFocalLength(&anim->roll, *time);
    }
    view->flags |= 2;
    view->flags |= 1;
}
