#include "game/vec.h"

typedef struct Vtx { float u, v; unsigned int color; float x, y, z; } Vtx;
typedef struct Img { char pad[0x40]; unsigned char c[4]; } Img;
typedef struct Spr { char pad[0x23E]; short id; } Spr;
typedef struct Mesh { char pad[0xEC]; Vtx *v; } Mesh;
extern Vec4 D_08A2A3C0[4];
void *memcpy(void *, const void *, unsigned int);
extern Img *ParticlePool_GetMatrix(int);
void func_08998BD4(Vec4 *, void *, Vec4 *);
void Particle_BuildQuad(Spr *s, Mesh *m, unsigned int idx)
{
    Vec4 q[4];
    Img *img;
    unsigned int i = 0;
    memcpy(q, D_08A2A3C0, sizeof(q));
    img = ParticlePool_GetMatrix(s->id);
    for (; i < 4; i++) {
        func_08998BD4(&q[i], img, &q[i]);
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
