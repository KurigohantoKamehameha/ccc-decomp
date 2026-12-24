#include "game/gfx_vertex.h"
#include "game/vec.h"
#include "game/particle.h"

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
void *memcpy(void *, const void *, unsigned int);
extern Img *ParticlePool_GetMatrix(int);
void Vfpu_Mat4TransformVec4(Vec4 *, void *, Vec4 *);

void Particle_BuildQuad(Particle *s, Mesh *m, unsigned int idx)
{
    Vec4 q[4];
    Img *img;
    unsigned int i = 0;
    memcpy(q, D_08A2A3C0, sizeof(q));
    img = ParticlePool_GetMatrix(s->node);
    for (; i < 4; i++) {
        Vfpu_Mat4TransformVec4(&q[i], img, &q[i]);
        m->v[idx + i].x = q[i].x;
        m->v[idx + i].y = q[i].y;
        m->v[idx + i].z = q[i].z;
        m->v[idx + i].color = (img->c[1] << 8 | img->c[0]) | (img->c[3] << 24 | img->c[2] << 16);
    }
    m->v[idx].u = 0.0f;
    m->v[idx].v = 0.0f;
    m->v[idx + 1].u = 0.0f;
    m->v[idx + 1].v = 1.0f;
    m->v[idx + 2].u = 1.0f;
    m->v[idx + 2].v = 0.0f;
    m->v[idx + 3].u = 1.0f;
    m->v[idx + 3].v = 1.0f;
}
}
