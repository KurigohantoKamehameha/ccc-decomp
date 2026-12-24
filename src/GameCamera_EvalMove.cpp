#include "game/game_camera.h"

struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *);
void Vfpu_Vec3Add(V *, const V *, const V *);
void Vfpu_Vec3Scale(V *, const V *, float);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(V &o, const V &a, const V &b) { V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Add(V &o, const V &a, const V &b) { const V *q = &b; V r; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline void Mul(V &o, const V &a, float k) { V r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline void Div(V &o, const V &a, float k) { V r; Vfpu_Vec3Scale(&r, &a, 1.0f / k); Copy(o, r); }

inline void DivD(V &o, const V &a, float k) { V r; float i = 1.0f / k; Vfpu_Vec3Scale(&r, &a, i); Copy(o, r); }
inline void Ease0(V &t, const V &a, const V &b, GameCamera *o, int n) { V s, m, d; Sub(d, b, a); const V *qm = &d; Mul(m, *qm, (float)(o->moveFrame)); const V *q = &m; DivD(s, *q, (float)n); Add(t, a, s); }
inline void Ease1(V &t, const V &a, const V &b, GameCamera *o, int n) { V s, m, d; Sub(d, b, a); const V *qm = &d; Mul(m, *qm, (float)((n * 2 - o->moveFrame + 1) * o->moveFrame / 2)); const V *q = &m; Div(s, *q, (float)((n + 1) * n / 2)); Add(t, a, s); }
inline void Ease2(V &t, const V &a, const V &b, GameCamera *o, int n) { V s, m, d; Sub(d, b, a); const V *qm = &d; Mul(m, *qm, (float)((o->moveFrame - 1) * o->moveFrame / 2)); const V *q = &m; Div(s, *q, (float)((n - 1) * n / 2)); Add(t, a, s); }
extern "C" int GameCamera_EvalMove(GameCamera *camera, int mode, int n, V *eye, V *at)
{
    int c = n; int done = 0;
    V u, t; V *pu = &u, *pt = &t;
    if (c < camera->moveFrame) return 1;
    switch (mode) {
    case 0:
        Ease0(t, (*(V *)&camera->moveFromEye), (*(V *)&camera->moveToEye), camera, c); *eye = t;
        Ease0(t, (*(V *)&camera->moveFromTarget), (*(V *)&camera->moveToTarget), camera, c); *at = t;
        break;
    case 1:
        Ease1(t, (*(V *)&camera->moveFromEye), (*(V *)&camera->moveToEye), camera, c); *eye = t;
        Ease1(t, (*(V *)&camera->moveFromTarget), (*(V *)&camera->moveToTarget), camera, c); *at = t;
        break;
    case 2:
        Ease2(t, (*(V *)&camera->moveFromEye), (*(V *)&camera->moveToEye), camera, c); *eye = t;
        Ease2(t, (*(V *)&camera->moveFromTarget), (*(V *)&camera->moveToTarget), camera, c); *at = t;
        break;
    }
    if (camera->moveFrame >= c) {
        *eye = (*(V *)&camera->moveToEye);
        *at = (*(V *)&camera->moveToTarget);
        done = 1;
    }
    camera->moveFrame++;
    return done;
}
