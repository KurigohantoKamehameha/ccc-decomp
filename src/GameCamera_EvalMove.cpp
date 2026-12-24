#include "game/game_camera.h"
#include "game/vec_copy.h"

extern "C" {
void Vfpu_Vec3Sub(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Add(Pos3W *, const Pos3W *, const Pos3W *);
void Vfpu_Vec3Scale(Pos3W *, const Pos3W *, float);
}
inline void Copy(Pos3W &o, const Pos3W &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(Pos3W &o, const Pos3W &a, const Pos3W &b) { Pos3W r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Add(Pos3W &o, const Pos3W &a, const Pos3W &b) { const Pos3W *q = &b; Pos3W r; Vfpu_Vec3Add(&r, &a, q); Copy(o, r); }
inline void Mul(Pos3W &o, const Pos3W &a, float k) { Pos3W r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); }
inline void Div(Pos3W &o, const Pos3W &a, float k) { Pos3W r; Vfpu_Vec3Scale(&r, &a, 1.0f / k); Copy(o, r); }

inline void DivD(Pos3W &o, const Pos3W &a, float k) { Pos3W r; float i = 1.0f / k; Vfpu_Vec3Scale(&r, &a, i); Copy(o, r); }
inline void Ease0(Pos3W &t, const Pos3W &a, const Pos3W &b, GameCamera *o, int n) { Pos3W s, m, d; Sub(d, b, a); const Pos3W *qm = &d; Mul(m, *qm, (float)(o->moveFrame)); const Pos3W *q = &m; DivD(s, *q, (float)n); Add(t, a, s); }
inline void Ease1(Pos3W &t, const Pos3W &a, const Pos3W &b, GameCamera *o, int n) { Pos3W s, m, d; Sub(d, b, a); const Pos3W *qm = &d; Mul(m, *qm, (float)((n * 2 - o->moveFrame + 1) * o->moveFrame / 2)); const Pos3W *q = &m; Div(s, *q, (float)((n + 1) * n / 2)); Add(t, a, s); }
inline void Ease2(Pos3W &t, const Pos3W &a, const Pos3W &b, GameCamera *o, int n) { Pos3W s, m, d; Sub(d, b, a); const Pos3W *qm = &d; Mul(m, *qm, (float)((o->moveFrame - 1) * o->moveFrame / 2)); const Pos3W *q = &m; Div(s, *q, (float)((n - 1) * n / 2)); Add(t, a, s); }
extern "C" int GameCamera_EvalMove(GameCamera *camera, int mode, int n, Pos3W *eye, Pos3W *at)
{
    int c = n; int done = 0;
    Pos3W u, t; Pos3W *pu = &u, *pt = &t;
    if (c < camera->moveFrame) return 1;
    switch (mode) {
    case 0:
        Ease0(t, (*(Pos3W *)&camera->moveFromEye), (*(Pos3W *)&camera->moveToEye), camera, c); *eye = t;
        Ease0(t, (*(Pos3W *)&camera->moveFromTarget), (*(Pos3W *)&camera->moveToTarget), camera, c); *at = t;
        break;
    case 1:
        Ease1(t, (*(Pos3W *)&camera->moveFromEye), (*(Pos3W *)&camera->moveToEye), camera, c); *eye = t;
        Ease1(t, (*(Pos3W *)&camera->moveFromTarget), (*(Pos3W *)&camera->moveToTarget), camera, c); *at = t;
        break;
    case 2:
        Ease2(t, (*(Pos3W *)&camera->moveFromEye), (*(Pos3W *)&camera->moveToEye), camera, c); *eye = t;
        Ease2(t, (*(Pos3W *)&camera->moveFromTarget), (*(Pos3W *)&camera->moveToTarget), camera, c); *at = t;
        break;
    }
    if (camera->moveFrame >= c) {
        *eye = (*(Pos3W *)&camera->moveToEye);
        *at = (*(Pos3W *)&camera->moveToTarget);
        done = 1;
    }
    camera->moveFrame++;
    return done;
}
