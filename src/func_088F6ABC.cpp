struct __attribute__((aligned(16))) Vec { float x, y, z, w; Vec() {} Vec(const Vec &o) : x(o.x), y(o.y), z(o.z) {} Vec &operator=(const Vec &o) { x = o.x; y = o.y; z = o.z; return *this; } };
struct __attribute__((aligned(16))) P { float x, y, z; int w; };
struct __attribute__((aligned(16))) Q { float x, y, z, w; };
struct M4;
struct Tri { union { int v[3]; unsigned int flag; }; int attr; int group; };
struct Group { int f0, f4; int *attrs; };
struct Cell { int n; int *tris; };
struct Mesh { int f0, f4; int numTris; int fC; Group *groups; Cell *cells; Tri *tris; P *verts; P *normals; short nx, nz; float ox, oz; };
struct Offset { int x, z; };
extern "C" {
extern Offset D_08A29840[1];
void Vfpu_Vec3Sub(Vec *, const P *, const P *);
void Vfpu_Vec3Normalize(Vec *, const P *);
void func_08998984(P *, const P *, const P *);
void func_08998BD4(Q *, const M4 *, const Q *);
int func_088F42D4(Q *, const P *, const P *, const P *, const P *, int);
}
inline void Copy(P &o, const Vec &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(P &o, const P &a, const P &b) { Vec r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline void Nrm(P &o, const P &a) { Vec r; Vfpu_Vec3Normalize(&r, &a); Copy(o, r); }
inline void Xform(P *v, const M4 *m) { Q r, in; in.x = v->x; in.y = v->y; in.z = v->z; in.w = 1.0f; func_08998BD4(&r, m, &in); if (r.w != 0.0f) { v->x = r.x / r.w; v->y = r.y / r.w; v->z = r.z / r.w; } else { v->x = r.x; v->y = r.y; v->z = r.z; } }
extern "C" Tri *func_088F6ABC(Mesh *m, P *a, P *b, int mask, int grid, Q *out, P *on, int *attr, M4 *xf) {
if (!m) return 0;
Q hit; P tri[3]; P n;
P *verts = m->verts;
Tri *ret = 0;
out->w = 99999.9f;
if (grid) {
int cx = (int)(a->x - m->ox) / 3; int cz = (int)(a->z - m->oz) / 3;
for (int k = 0; k < 9; k++) {
int x = cx + D_08A29840[k].x; if (x < 0 || x > m->nx - 1) continue; int z = cz + D_08A29840[k].z; if (z < 0 || z > m->nz - 1) continue; {
Cell *cell = &m->cells[z * m->nx + cx + D_08A29840[k].x];
for (int j = 0; j < cell->n; j++) {
Tri *t = &m->tris[cell->tris[j]];
P cr, e, f;
if ((m->groups[t->group].attrs[t->attr] & mask) == mask || !mask) {
tri[0] = verts[t->v[0]]; tri[1] = verts[t->v[1]]; tri[2] = verts[t->v[2]];
n = m->normals[cell->tris[j]];
if (xf) {
for (int i = 0; i < 3; i++) Xform(&tri[i], xf);
Sub(e, tri[0], tri[1]); P *pe = &e; Sub(f, tri[0], tri[2]); P *pf = &f;
P *pc = &cr; func_08998984(&cr, &e, &f); n = cr; Nrm(cr, n); n = cr;
}
if (func_088F42D4(&hit, a, b, tri, &n, 3) && hit.w < out->w) {
*out = hit; ret = t;
if (attr) *attr = m->groups[t->group].attrs[t->attr];
if (on) *on = n;
}
}
}
}
}
} else {
for (int k = 0; k < m->numTris; k++) {
Tri *t = &m->tris[k];
P cr, e, f;
int at = m->groups[t->group].attrs[t->attr]; at &= mask; if (at != mask && mask) continue; {
tri[0] = verts[t->v[0]]; tri[1] = verts[t->v[1]]; tri[2] = verts[t->v[2]];
n = m->normals[k];
if (xf) {
for (int i = 0; i < 3; i++) Xform(&tri[i], xf);
Sub(e, tri[0], tri[1]); P *pe = &e; Sub(f, tri[0], tri[2]); P *pf = &f;
P *pc = &cr; func_08998984(&cr, &e, &f); n = cr; Nrm(cr, n); n = cr;
}
if (func_088F42D4(&hit, a, b, tri, &n, 3) && hit.w < out->w) {
*out = hit; ret = t;
if (attr) *attr = m->groups[t->group].attrs[t->attr];
if (on) *on = n;
}
}
}
}
return ret;
}
