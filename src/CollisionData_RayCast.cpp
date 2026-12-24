#include "game/vec_copy.h"
#include "game/vec.h"
#include "game/collision.h"
struct M4;

struct Group {
    int f0, f4;
    int *attrs;
};

struct Cell {
    int n;
    int *tris;
};

struct Offset {
    int x, z;
};

extern "C" {
extern Offset D_08A29840[1];
void Vfpu_Vec3Sub(Vec3Copy *, const Vec3WA *, const Vec3WA *);
void Vfpu_Vec3Normalize(Vec3Copy *, const Vec3WA *);
void Vfpu_Vec3Cross(Vec3WA *, const Vec3WA *, const Vec3WA *);
void Vfpu_Mat4TransformVec4(Vec4A *, const M4 *, const Vec4A *);
int Geom_SegmentVsPolygon(Vec4A *, const Vec3WA *, const Vec3WA *, const Vec3WA *, const Vec3WA *, int);
}

inline void Copy(Vec3WA &o, const Vec3Copy &r)
{
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

inline void Sub(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3Copy r;
    Vfpu_Vec3Sub(&r, &a, &b);
    Copy(o, r);
}

inline void Nrm(Vec3WA &o, const Vec3WA &a)
{
    Vec3Copy r;
    Vfpu_Vec3Normalize(&r, &a);
    Copy(o, r);
}

inline void Xform(Vec3WA *v, const M4 *m)
{
    Vec4A r, in;
    in.x = v->x;
    in.y = v->y;
    in.z = v->z;
    in.w = 1.0f;
    Vfpu_Mat4TransformVec4(&r, m, &in);
    if (r.w != 0.0f) {
        v->x = r.x / r.w;
        v->y = r.y / r.w;
        v->z = r.z / r.w;
    } else {
        v->x = r.x;
        v->y = r.y;
        v->z = r.z;
    }
}

extern "C" CollisionTriangle *CollisionData_RayCast(CollisionMesh *collisionMesh, Vec3WA *a, Vec3WA *b, int mask, int grid, Vec4A *out, Vec3WA *on, int *attr, Mat4 *xf)
{
    if (!collisionMesh)
        return 0;
    Vec4A hit;
    Vec3WA tri[3];
    Vec3WA n;
    Vec3WA *verts = ((Vec3WA *)collisionMesh->vertices);
    CollisionTriangle *ret = 0;
    out->w = 99999.9f;
    if (grid) {
        int cx = (int)(a->x - collisionMesh->originX) / 3;
        int cz = (int)(a->z - collisionMesh->originZ) / 3;
        for (int k = 0; k < 9; k++) {
            int x = cx + D_08A29840[k].x;
            if (x < 0 || x > collisionMesh->width - 1)
                continue;
            int z = cz + D_08A29840[k].z;
            if (z < 0 || z > collisionMesh->depth - 1)
                continue;
            {
                Cell *cell = &((Cell *)collisionMesh->cells)[z * collisionMesh->width + cx + D_08A29840[k].x];
                for (int j = 0; j < cell->n; j++) {
                    CollisionTriangle *t = &((CollisionTriangle *)collisionMesh->triangles)[cell->tris[j]];
                    Vec3WA cr, e, f;
                    if ((((Group *)collisionMesh->groups)[t->group].attrs[t->attributes] & mask) == mask || !mask) {
                        tri[0] = verts[t->vertices[0]];
                        tri[1] = verts[t->vertices[1]];
                        tri[2] = verts[t->vertices[2]];
                        n = ((Vec3WA *)collisionMesh->normals)[cell->tris[j]];
                        if (xf) {
                            for (int i = 0; i < 3; i++)
                                Xform(&tri[i], (const M4 *)xf);
                            Sub(e, tri[0], tri[1]);
                            Vec3WA *pe = &e;
                            Sub(f, tri[0], tri[2]);
                            Vec3WA *pf = &f;
                            Vec3WA *pc = &cr;
                            Vfpu_Vec3Cross(&cr, &e, &f);
                            n = cr;
                            Nrm(cr, n);
                            n = cr;
                        }
                        if (Geom_SegmentVsPolygon(&hit, a, b, tri, &n, 3) && hit.w < out->w) {
                            *out = hit;
                            ret = t;
                            if (attr)
                                *attr = ((Group *)collisionMesh->groups)[t->group].attrs[t->attributes];
                            if (on)
                                *on = n;
                        }
                    }
                }
            }
        }
    } else {
        for (int k = 0; k < collisionMesh->triCount; k++) {
            CollisionTriangle *t = &((CollisionTriangle *)collisionMesh->triangles)[k];
            Vec3WA cr, e, f;
            int at = ((Group *)collisionMesh->groups)[t->group].attrs[t->attributes];
            at &= mask;
            if (at != mask && mask)
                continue;
            {
                tri[0] = verts[t->vertices[0]];
                tri[1] = verts[t->vertices[1]];
                tri[2] = verts[t->vertices[2]];
                n = ((Vec3WA *)collisionMesh->normals)[k];
                if (xf) {
                    for (int i = 0; i < 3; i++)
                        Xform(&tri[i], (const M4 *)xf);
                    Sub(e, tri[0], tri[1]);
                    Vec3WA *pe = &e;
                    Sub(f, tri[0], tri[2]);
                    Vec3WA *pf = &f;
                    Vec3WA *pc = &cr;
                    Vfpu_Vec3Cross(&cr, &e, &f);
                    n = cr;
                    Nrm(cr, n);
                    n = cr;
                }
                if (Geom_SegmentVsPolygon(&hit, a, b, tri, &n, 3) && hit.w < out->w) {
                    *out = hit;
                    ret = t;
                    if (attr)
                        *attr = ((Group *)collisionMesh->groups)[t->group].attrs[t->attributes];
                    if (on)
                        *on = n;
                }
            }
        }
    }
    return ret;
}
