#include "game/gfx_vertex.h"
#include "game/vec.h"
#include "game/particle.h"
#include "game/libc_funcs.h"
#include "game/particle_funcs.h"
#include "game/particle_pool_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
typedef struct Img {
    char pad[0x40];
    unsigned char c[4];
} Img;

typedef struct Mesh {
    char pad[0xEC];
    TexColorVertex *v;
} Mesh;

extern Vec4 D_08A2A3C0[4];

void Particle_BuildQuad(Particle *s, Emitter *emitter, unsigned int idx)
{
    Vec4 q[4];
    Img *img;
    unsigned int i = 0;
    memcpy(q, D_08A2A3C0, sizeof(q));
    img = (Img *)ParticlePool_GetMatrix(s->node);
    for (; i < 4; i++) {
        Vfpu_Mat4TransformVec4(&q[i], img, &q[i]);
        ((Mesh *)emitter)->v[idx + i].x = q[i].x;
        ((Mesh *)emitter)->v[idx + i].y = q[i].y;
        ((Mesh *)emitter)->v[idx + i].z = q[i].z;
        ((Mesh *)emitter)->v[idx + i].color = (img->c[1] << 8 | img->c[0]) | (img->c[3] << 24 | img->c[2] << 16);
    }
    ((Mesh *)emitter)->v[idx].u = 0.0f;
    ((Mesh *)emitter)->v[idx].v = 0.0f;
    ((Mesh *)emitter)->v[idx + 1].u = 0.0f;
    ((Mesh *)emitter)->v[idx + 1].v = 1.0f;
    ((Mesh *)emitter)->v[idx + 2].u = 1.0f;
    ((Mesh *)emitter)->v[idx + 2].v = 0.0f;
    ((Mesh *)emitter)->v[idx + 3].u = 1.0f;
    ((Mesh *)emitter)->v[idx + 3].v = 1.0f;
}
}
