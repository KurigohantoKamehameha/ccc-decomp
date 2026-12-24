#include "game/vec.h"
#include "game/game_camera.h"
extern "C" { float func_08988F74(float); float func_08988E4C(float); int rand(void); int Event_Get(void); extern int g_CameraShakeFrame; extern float g_CameraShakePhaseX, g_CameraShakePhaseY; }
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
inline float Lerp(float a, float b, float t) { return a + (b - a) * t; }
inline float Max(float a, float b) { if (!(a < b)) b = a; return b; }
extern "C" void GameCamera_UpdateShake(GameCamera *o)
{
    if (!o->shakeForever) {
        if (o->shakeFrames < o->shakeFrame || o->shakeFrame == -1)
            return;
    }
    Vec3A a;
    Vec3A *pa = &a;
    Vec3A b;
    Vec3A *pb = &b;
    a.x = o->shakeEye.x;
    a.y = o->shakeEye.y;
    a.z = o->shakeEye.z;
    b.x = o->shakeTarget.x;
    b.y = o->shakeTarget.y;
    b.z = o->shakeTarget.z;
    float zero = 0.0f;
    float ax = 0, ay = 0;
    Vec3A d;
    Vec3A *pd = &d;
    int n;
    int *pn = &n;
    int alt = 1;
    switch (o->shakeMode) {
    case 1:
        float t = (float)o->shakeFrame / (float)o->shakeFrames;
        ax = Lerp(o->shakeX, zero, t);
        ay = Lerp(o->shakeY, zero, t);
        break;
    case 2:
        {
            float t = (float)o->shakeFrame / (float)o->shakeFrames;
            ax = Lerp(zero, o->shakeX, t);
            ay = Lerp(zero, o->shakeY, t);
            break;
        }
    case 3:
        alt = 0;
        ax = o->shakeX * func_08988F74(g_CameraShakePhaseX * 0.017453292f);
        ay = o->shakeY * func_08988F74(g_CameraShakePhaseY * 0.017453292f);
        g_CameraShakePhaseX += 90.0f;
        g_CameraShakePhaseY += 90.0f;
        if (g_CameraShakeFrame < 5) {
            o->shakeX *= 0.8f;
            o->shakeY *= 0.8f;
        } else if (g_CameraShakeFrame < 9) {
            o->shakeX *= 0.75f;
            o->shakeY *= 0.75f;
        } else {
            o->shakeX *= 0.6f;
            o->shakeY *= 0.6f;
        }
        o->shakeX = Max(o->shakeX, zero);
        o->shakeY = Max(o->shakeY, zero);
        if (++g_CameraShakeFrame >= 30 && o->shakeForever)
            g_CameraShakeFrame = 30;
        a.x += ax;
        b.x += ax;
        a.y += ay;
        b.y += ay;
        break;
    case 0:
    case 4:
        int ev = Event_Get();
        alt = 0;
        a = (*(Vec3A *)&o->eye);
        b = (*(Vec3A *)&o->target);
        Rng r;
        g_CameraShakePhaseX = r.next() % 360;
        g_CameraShakePhaseY = r.next() % 360;
        ax = o->shakeX * func_08988E4C(g_CameraShakePhaseX * 0.017453292f);
        ay = o->shakeY * func_08988F74(g_CameraShakePhaseY * 0.017453292f);
        if (++g_CameraShakeFrame >= 30 && o->shakeForever)
            g_CameraShakeFrame = 30;
        if (ev) {
            a.x = o->shakeEye.x + ax;
            b.x = o->shakeTarget.x + ax;
            a.y = o->shakeEye.y + ay;
            b.y = o->shakeTarget.y + ay;
        } else {
            a.x += ax;
            b.x += ax;
            a.y += ay;
            b.y += ay;
        }
        break;
    default:
        ax = o->shakeX;
        ay = o->shakeY;
        break;
    }
    if (alt) {
        if (o->shakeFrame % 2 == 0) {
            a.x += ax;
            a.y -= ay;
            b.x += ax;
            b.y -= ay;
        } else {
            a.x -= ax;
            a.y += ay;
            b.x -= ax;
            b.y += ay;
        }
    }
    if (!o->shakeForever) {
        if (++o->shakeFrame == o->shakeFrames) {
            if (o->shakeMode != 4) {
                a = (*(Vec3A *)&o->shakeEye);
                b = (*(Vec3A *)&o->shakeTarget);
            } else
                o->shakeFrame = -1;
        }
    }
    (*(Vec3A *)&o->eye) = a;
    (*(Vec3A *)&o->target) = b;
}
