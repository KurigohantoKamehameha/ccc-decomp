#include "game/vec.h"
#include "game/game_camera.h"
extern "C" { float func_08988F74(float); float func_08988E4C(float); int rand(void); int Event_Get(void); extern int g_CameraShakeFrame; extern float g_CameraShakePhaseX, g_CameraShakePhaseY; }
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
inline float Lerp(float a, float b, float t) { return a + (b - a) * t; }
inline float Max(float a, float b) { if (!(a < b)) b = a; return b; }
extern "C" void GameCamera_UpdateShake(GameCamera *camera)
{
    if (!camera->shakeForever) {
        if (camera->shakeFrames < camera->shakeFrame || camera->shakeFrame == -1)
            return;
    }
    Vec3A a;
    Vec3A *pa = &a;
    Vec3A b;
    Vec3A *pb = &b;
    a.x = camera->shakeEye.x;
    a.y = camera->shakeEye.y;
    a.z = camera->shakeEye.z;
    b.x = camera->shakeTarget.x;
    b.y = camera->shakeTarget.y;
    b.z = camera->shakeTarget.z;
    float zero = 0.0f;
    float ax = 0, ay = 0;
    Vec3A d;
    Vec3A *pd = &d;
    int n;
    int *pn = &n;
    int alt = 1;
    switch (camera->shakeMode) {
    case 1:
        float t = (float)camera->shakeFrame / (float)camera->shakeFrames;
        ax = Lerp(camera->shakeX, zero, t);
        ay = Lerp(camera->shakeY, zero, t);
        break;
    case 2:
        {
            float t = (float)camera->shakeFrame / (float)camera->shakeFrames;
            ax = Lerp(zero, camera->shakeX, t);
            ay = Lerp(zero, camera->shakeY, t);
            break;
        }
    case 3:
        alt = 0;
        ax = camera->shakeX * func_08988F74(g_CameraShakePhaseX * 0.017453292f);
        ay = camera->shakeY * func_08988F74(g_CameraShakePhaseY * 0.017453292f);
        g_CameraShakePhaseX += 90.0f;
        g_CameraShakePhaseY += 90.0f;
        if (g_CameraShakeFrame < 5) {
            camera->shakeX *= 0.8f;
            camera->shakeY *= 0.8f;
        } else if (g_CameraShakeFrame < 9) {
            camera->shakeX *= 0.75f;
            camera->shakeY *= 0.75f;
        } else {
            camera->shakeX *= 0.6f;
            camera->shakeY *= 0.6f;
        }
        camera->shakeX = Max(camera->shakeX, zero);
        camera->shakeY = Max(camera->shakeY, zero);
        if (++g_CameraShakeFrame >= 30 && camera->shakeForever)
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
        a = (*(Vec3A *)&camera->eye);
        b = (*(Vec3A *)&camera->target);
        Rng r;
        g_CameraShakePhaseX = r.next() % 360;
        g_CameraShakePhaseY = r.next() % 360;
        ax = camera->shakeX * func_08988E4C(g_CameraShakePhaseX * 0.017453292f);
        ay = camera->shakeY * func_08988F74(g_CameraShakePhaseY * 0.017453292f);
        if (++g_CameraShakeFrame >= 30 && camera->shakeForever)
            g_CameraShakeFrame = 30;
        if (ev) {
            a.x = camera->shakeEye.x + ax;
            b.x = camera->shakeTarget.x + ax;
            a.y = camera->shakeEye.y + ay;
            b.y = camera->shakeTarget.y + ay;
        } else {
            a.x += ax;
            b.x += ax;
            a.y += ay;
            b.y += ay;
        }
        break;
    default:
        ax = camera->shakeX;
        ay = camera->shakeY;
        break;
    }
    if (alt) {
        if (camera->shakeFrame % 2 == 0) {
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
    if (!camera->shakeForever) {
        if (++camera->shakeFrame == camera->shakeFrames) {
            if (camera->shakeMode != 4) {
                a = (*(Vec3A *)&camera->shakeEye);
                b = (*(Vec3A *)&camera->shakeTarget);
            } else
                camera->shakeFrame = -1;
        }
    }
    (*(Vec3A *)&camera->eye) = a;
    (*(Vec3A *)&camera->target) = b;
}
