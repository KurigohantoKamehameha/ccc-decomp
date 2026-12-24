#include "game/vec.h"
#include "game/particle.h"
#include "game/emitter.h"
#include "game/zoom_blur.h"
extern "C" {

extern int ColorKeys_GetBlend(int);
extern void sceGuBlendFunc(int, int, int, unsigned int, unsigned int);
extern float ScaleKeys_GetRandomX(void *);
extern float ScaleKeys_GetRandomY(void *);
extern void EffectScreen_DrawZoomBlur(ZoomBlur *);

void Particle_DrawBlur(Particle *a, Emitter *b, int arg2)
{
    if (!b || !a) {
        return;
    }
    int mode = ColorKeys_GetBlend((*(int *)&b->colorKeys));
    if (mode == 0) {
        sceGuBlendFunc(0, 2, 3, 0, 0);
    } else if (mode == 1) {
        sceGuBlendFunc(0, 2, 10, 0, 0xFFFFFFFF);
    } else if (mode == 2) {
        sceGuBlendFunc(2, 2, 10, 0, 0xFFFFFFFF);
    } else if (mode == 3) {
        sceGuBlendFunc(0, 2, 1, 0, 0);
    }
    Vec2 v2 = (*(Vec2 *)&b->direction.spreadAngle);
    Vec2 *pv2 = &v2;
    int x0 = (int)v2.x;
    int x1 = (int)(v2.y + v2.x);
    int c0 = a->red;
    int c1 = a->green;
    int c2 = a->blue;
    int c3 = a->alpha;
    int id = b->rate.count;
    Vec3 v3 = a->scale;
    Vec3 *pv3 = &v3;
    float px = v3.x;
    float py = v3.y;
    float pz = v3.z;
    float sx = 1.0f;
    float sy = 1.0f;
    void *tex = b->scaleKeys;
    if (tex) {
        sx = ScaleKeys_GetRandomX(tex);
        sy = ScaleKeys_GetRandomY(tex);
    }
    float u0 = b->position.position.x;
    float u1 = b->position.position.y;
    ZoomBlur p;
    p.count = id;
    p.alphaStart = x0;
    p.alphaEnd = x1;
    p.red = c0;
    p.green = c1;
    p.blue = c2;
    p.alpha = c3;
    p.startScaleX = px;
    p.startScaleY = py;
    p.textureScale = pz;
    p.scaleX = sx;
    p.scaleY = sy;
    p.offsetX = u0;
    p.offsetY = u1;
    EffectScreen_DrawZoomBlur(&p);
}
}
