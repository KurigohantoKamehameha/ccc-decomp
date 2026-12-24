#include "game/vec.h"
#include "game/particle.h"
struct Emitter;
#ifdef __cplusplus
extern "C" {
#endif

void Particle_GetWorldPos(Particle *, Vec3 *);
void *EffectContext_GetEffect(void);
void Effect_AddLight(void *, Vec3 *, Vec3 *, float);
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

void Particle_AddLight(Particle *o, Emitter *emitter)
{
    Vec3 v, c;
    float s = o->scale.x;
    if (o->scale.x != 0.0f) {
        int r = o->red * o->lightRed;
        int g = o->green * o->lightGreen;
        int b = o->blue * o->lightBlue;
        {
            int r1 = MIN(MAX(r, 0), 255);
            int g1 = MIN(MAX(g, 0), 255);
            int b1 = MIN(MAX(b, 0), 255);
            c.x = r1 * (1.0f / 255.0f);
            c.y = g1 * (1.0f / 255.0f);
            c.z = b1 * (1.0f / 255.0f);
        }
        {
            float q = o->scale.x * o->scale.x;
            Particle_GetWorldPos(o, &v);
            Effect_AddLight(EffectContext_GetEffect(), &v, &c, q);
        }
    }
}
#ifdef __cplusplus
}
#endif
