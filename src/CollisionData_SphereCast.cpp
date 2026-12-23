#include "game/vec.h"

struct __attribute__((aligned(16))) Vec { float x, y, z, w; Vec() {} Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {} Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct M4;
struct Tri { union { int v[3]; unsigned int flag; }; int attr; int group; };
struct Group { int f0, f4; int *attrs; };
struct Cell { int n; int *tris; };
struct Mesh { int f0, f4; int numTris; int fC; Group *groups; Cell *cells; Tri *tris; Vec3WA *verts; Vec3WA *normals; short nx, nz; float ox, oz; };
struct Offset { int x, z; };
extern "C" {
extern Offset D_08A29840[1];
void Vfpu_Vec3Sub(Vec *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Normalize(Vec *, const Vec3WA *);
void func_08998984(Vec3WA *, const Vec3WA *, const Vec3WA *);
void func_08998BD4(Vec4A *, const M4 *, const Vec4A *);
int Geom_SphereVsPolygon(Vec4A *, const Vec3WA *, const Vec3WA *, Vec3WA *, int, int, float);
}
inline void Copy(Vec3WA &o, const Vec &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b) { Vec r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Nrm(Vec3WA &o, const Vec3WA &a) { Vec r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
inline void Xform(Vec3WA *v, const M4 *m) { Vec4A r, in; in.x = v->x; in.y = v->y; in.z = v->z; in.w = 1.0f; func_08998BD4(&r, m, &in); if (r.w != 0.0f) { v->x = r.x / r.w; v->y = r.y / r.w; v->z = r.z / r.w; } else { v->x = r.x; v->y = r.y; v->z = r.z; } }
extern "C" Tri *CollisionData_SphereCast(Mesh *m, Vec3WA *a, int mask, int grid, Vec4A *out, Vec3WA *on, int *count, M4 *xf, float rad) {
Vec4A hit; Vec3WA tri[3]; int j;
int mode = 2; Vec3WA *verts = m->verts; Tri *ret = 0;
out->w = -99999.9f;
if (grid) {
int cx = (int)(a->x - m->ox) / 3; int cz = (int)(a->z - m->oz) / 3;
for (int k = 0; k < 9; k++) {
int x = cx + D_08A29840[k].x; int z = cz + D_08A29840[k].z; if (x >= 0 && x <= m->nx - 1 && z >= 0 && z <= m->nz - 1) {
Cell *cell = &m->cells[z * m->nx + cx + D_08A29840[k].x];
for (j = 0; j < cell->n; j++) {
Tri *t = &m->tris[cell->tris[j]];
Vec3WA n, cr, e, f;
if ((m->groups[t->group].attrs[t->attr] & mask) == mask || !mask) {
tri[0] = verts[t->v[0]]; tri[1] = verts[t->v[1]]; tri[2] = verts[t->v[2]];
n = m->normals[cell->tris[j]];
if (xf) {
for (int i = 0; i < 3; i++) Xform(&tri[i], xf);
Sub(e, tri[0], tri[1]); Vec3WA *pe = &e; Sub(f, tri[0], tri[2]); Vec3WA *pf = &f;
Vec3WA *pc = &cr; func_08998984(&cr, &e, &f); n = cr; Nrm(cr, n); n = cr;
}
int r, old; r = Geom_SphereVsPolygon(&hit, a, tri, &n, 3, old = mode, rad);
if (r) { int best = 0; if (r == 2 && old == 1) continue;
if (r == 1 && old == 2) best = 1; else if (hit.w > out->w) best = 1;
if (best) {
mode = r; *out = hit; ret = t;
if (on) *on = n;
}
if (count) (*count)++;
}
}
}
}
}
} else {
for (j = 0; j < m->numTris; j++) {
Tri *t = &m->tris[j];
Vec3WA n, cr, e, f;
if ((m->groups[t->group].attrs[t->attr] & mask) == mask || !mask) {
tri[0] = verts[t->v[0]]; tri[1] = verts[t->v[1]]; tri[2] = verts[t->v[2]];
n = m->normals[j];
if (xf) {
for (int i = 0; i < 3; i++) Xform(&tri[i], xf);
Sub(e, tri[0], tri[1]); Vec3WA *pe = &e; Sub(f, tri[0], tri[2]); Vec3WA *pf = &f;
Vec3WA *pc = &cr; func_08998984(&cr, &e, &f); n = cr; Nrm(cr, n); n = cr;
}
int r, old; r = Geom_SphereVsPolygon(&hit, a, tri, &n, 3, old = mode, rad);
if (!r) continue; int best = 0; if (r == 2 && old == 1) continue; {
if (r == 1 && old == 2) best = 1; else if (hit.w > out->w) best = 1;
if (best) {
mode = r; *out = hit; ret = t;
if (on) *on = n;
}
if (count) (*count)++;
}
}
}
}
return ret;
}
