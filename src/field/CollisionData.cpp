#include "game/collision.h"
#include "game/collision_data_funcs.h"
#include "game/collision_data_globals.h"
#include "game/design_data.h"
#include "game/file_funcs.h"
#include "game/geom_funcs.h"
#include "game/mem_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops;

struct Hp {
    int f0, f4, f8;
    unsigned char bC, bD;
    char p[2];
    int f10;
    int f14;
    void *vt;
    Hp();
    ~Hp();
};

struct A {
    int f0;
    int n;
    char *p;
};

struct B {
    int n;
    char *p;
};

CollisionMesh *CollisionData_Load(const void *name, int mode)
{
    Hp hp;
    CollisionMesh *h = (CollisionMesh *)(File_Load((const char *)name, mode, 0, -1, 0, 0));
    char *p;
    int i;
    if (h == 0)
        return 0;
    p = (char *)(h + 1);
    h->vertices = (Vec3WA *)p;
    p += h->vertexCount * 16;
    h->normals = (Vec3WA *)p;
    p += h->triCount * 16;
    h->groups = (A *)p;
    p += h->groupCount * 12;
    h->cells = (B *)p;
    p += h->cellCount * 8;
    for (i = 0; i < h->groupCount; i++) {
        ((A *)h->groups)[i].p = p;
        p += ((A *)h->groups)[i].n * 4;
    }
    for (i = 0; i < h->cellCount; i++) {
        ((B *)h->cells)[i].p = p;
        p += ((B *)h->cells)[i].n * 4;
    }
    h->triangles = p;
    return h;
}

void CollisionData_Free(void *p)
{
    if (p)
        File_Free(p);
}

void *CollisionData_NewSeenFlags(DesignData *designData)
{
    if (designData)
        return Mem_NewArray(designData->partCount * 4);
    return 0;
}

void CollisionData_DeleteSeenFlags(void *p)
{
    if (p)
        Mem_FreeHeap3(p);
}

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

inline void Transform(Vec3WA *v, const M4 *m)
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

CollisionTriangle *CollisionData_RayCast(
    CollisionMesh *collisionMesh, Vec3WA *a, Vec3WA *b, int mask, int grid, Vec4A *out, Vec3WA *on, int *attr, Mat4 *xf)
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
            int x = cx + ((Offset *)&D_08A29840)[k].x;
            if (x < 0 || x > collisionMesh->width - 1)
                continue;
            int z = cz + ((Offset *)&D_08A29840)[k].z;
            if (z < 0 || z > collisionMesh->depth - 1)
                continue;
            {
                Cell *cell =
                    &((Cell *)collisionMesh->cells)[z * collisionMesh->width + cx + ((Offset *)&D_08A29840)[k].x];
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
                                Transform(&tri[i], (const M4 *)xf);
                            Sub(e, tri[0], tri[1]);
                            Vec3WA *pe = &e;
                            Sub(f, tri[0], tri[2]);
                            Vec3WA *pf = &f;
                            Vec3WA *pc = &cr;
                            Vfpu_Vec3Cross(&cr, &e, &f);
                            n = cr;
                            Normalize(cr, n);
                            n = cr;
                        }
                        if (Geom_SegmentVsPolygon((Vec3Copy *)&hit, a, b, tri, &n, 3) && hit.w < out->w) {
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
                        Transform(&tri[i], (const M4 *)xf);
                    Sub(e, tri[0], tri[1]);
                    Vec3WA *pe = &e;
                    Sub(f, tri[0], tri[2]);
                    Vec3WA *pf = &f;
                    Vec3WA *pc = &cr;
                    Vfpu_Vec3Cross(&cr, &e, &f);
                    n = cr;
                    Normalize(cr, n);
                    n = cr;
                }
                if (Geom_SegmentVsPolygon((Vec3Copy *)&hit, a, b, tri, &n, 3) && hit.w < out->w) {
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

CollisionTriangle *CollisionData_SphereCast(CollisionMesh *collisionMesh, Vec3WA *a, int mask, int grid, Vec4A *out,
    Vec3WA *on, int *count, Mat4 *xf, float rad)
{
    Vec4A hit;
    Vec3WA tri[3];
    int j;
    int mode = 2;
    Vec3WA *verts = ((Vec3WA *)collisionMesh->vertices);
    CollisionTriangle *ret = 0;
    out->w = -99999.9f;
    if (grid) {
        int cx = (int)(a->x - collisionMesh->originX) / 3;
        int cz = (int)(a->z - collisionMesh->originZ) / 3;
        for (int k = 0; k < 9; k++) {
            int x = cx + ((Offset *)&D_08A29840)[k].x;
            int z = cz + ((Offset *)&D_08A29840)[k].z;
            if (x >= 0 && x <= collisionMesh->width - 1 && z >= 0 && z <= collisionMesh->depth - 1) {
                Cell *cell =
                    &((Cell *)collisionMesh->cells)[z * collisionMesh->width + cx + ((Offset *)&D_08A29840)[k].x];
                for (j = 0; j < cell->n; j++) {
                    CollisionTriangle *t = &((CollisionTriangle *)collisionMesh->triangles)[cell->tris[j]];
                    Vec3WA n, cr, e, f;
                    if ((((Group *)collisionMesh->groups)[t->group].attrs[t->attributes] & mask) == mask || !mask) {
                        tri[0] = verts[t->vertices[0]];
                        tri[1] = verts[t->vertices[1]];
                        tri[2] = verts[t->vertices[2]];
                        n = ((Vec3WA *)collisionMesh->normals)[cell->tris[j]];
                        if (xf) {
                            for (int i = 0; i < 3; i++)
                                Transform(&tri[i], (const M4 *)xf);
                            Sub(e, tri[0], tri[1]);
                            Vec3WA *pe = &e;
                            Sub(f, tri[0], tri[2]);
                            Vec3WA *pf = &f;
                            Vec3WA *pc = &cr;
                            Vfpu_Vec3Cross(&cr, &e, &f);
                            n = cr;
                            Normalize(cr, n);
                            n = cr;
                        }
                        int r, old;
                        r = Geom_SphereVsPolygon(&hit, a, tri, &n, 3, old = mode, rad);
                        if (r) {
                            int best = 0;
                            if (r == 2 && old == 1)
                                continue;
                            if (r == 1 && old == 2)
                                best = 1;
                            else if (hit.w > out->w)
                                best = 1;
                            if (best) {
                                mode = r;
                                *out = hit;
                                ret = t;
                                if (on)
                                    *on = n;
                            }
                            if (count)
                                (*count)++;
                        }
                    }
                }
            }
        }
    } else {
        for (j = 0; j < collisionMesh->triCount; j++) {
            CollisionTriangle *t = &((CollisionTriangle *)collisionMesh->triangles)[j];
            Vec3WA n, cr, e, f;
            if ((((Group *)collisionMesh->groups)[t->group].attrs[t->attributes] & mask) == mask || !mask) {
                tri[0] = verts[t->vertices[0]];
                tri[1] = verts[t->vertices[1]];
                tri[2] = verts[t->vertices[2]];
                n = ((Vec3WA *)collisionMesh->normals)[j];
                if (xf) {
                    for (int i = 0; i < 3; i++)
                        Transform(&tri[i], (const M4 *)xf);
                    Sub(e, tri[0], tri[1]);
                    Vec3WA *pe = &e;
                    Sub(f, tri[0], tri[2]);
                    Vec3WA *pf = &f;
                    Vec3WA *pc = &cr;
                    Vfpu_Vec3Cross(&cr, &e, &f);
                    n = cr;
                    Normalize(cr, n);
                    n = cr;
                }
                int r, old;
                r = Geom_SphereVsPolygon(&hit, a, tri, &n, 3, old = mode, rad);
                if (!r)
                    continue;
                int best = 0;
                if (r == 2 && old == 1)
                    continue;
                {
                    if (r == 1 && old == 2)
                        best = 1;
                    else if (hit.w > out->w)
                        best = 1;
                    if (best) {
                        mode = r;
                        *out = hit;
                        ret = t;
                        if (on)
                            *on = n;
                    }
                    if (count)
                        (*count)++;
                }
            }
        }
    }
    return ret;
}
