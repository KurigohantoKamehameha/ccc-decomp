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
    CollisionMesh *collisionMesh = (CollisionMesh *)(File_Load((const char *)name, mode, 0, -1, 0, 0));
    char *p;
    int i;
    if (collisionMesh == 0)
        return 0;
    p = (char *)(collisionMesh + 1);
    collisionMesh->vertices = (Vec3WA *)p;
    p += collisionMesh->vertexCount * 16;
    collisionMesh->normals = (Vec3WA *)p;
    p += collisionMesh->triCount * 16;
    collisionMesh->groups = (A *)p;
    p += collisionMesh->groupCount * 12;
    collisionMesh->cells = (B *)p;
    p += collisionMesh->cellCount * 8;
    for (i = 0; i < collisionMesh->groupCount; i++) {
        ((A *)collisionMesh->groups)[i].p = p;
        p += ((A *)collisionMesh->groups)[i].n * 4;
    }
    for (i = 0; i < collisionMesh->cellCount; i++) {
        ((B *)collisionMesh->cells)[i].p = p;
        p += ((B *)collisionMesh->cells)[i].n * 4;
    }
    collisionMesh->triangles = p;
    return collisionMesh;
}

void CollisionData_Free(void *data)
{
    if (data)
        File_Free(data);
}

void *CollisionData_NewSeenFlags(DesignData *designData)
{
    if (designData)
        return Mem_NewArray(designData->partCount * 4);
    return 0;
}

void CollisionData_DeleteSeenFlags(void *flags)
{
    if (flags)
        Mem_FreeHeap3(flags);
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

CollisionTriangle *CollisionData_RayCast(CollisionMesh *collisionMesh, Vec3WA *a, Vec3WA *b, int mask, int useGrid,
    Vec4A *out, Vec3WA *outNormal, int *attr, Mat4 *matrix)
{
    if (!collisionMesh)
        return 0;
    Vec4A hit;
    Vec3WA tri[3];
    Vec3WA normal;
    Vec3WA *verts = ((Vec3WA *)collisionMesh->vertices);
    CollisionTriangle *result = 0;
    out->w = 99999.9f;
    if (useGrid) {
        int cellX = (int)(a->x - collisionMesh->originX) / 3;
        int cellZ = (int)(a->z - collisionMesh->originZ) / 3;
        for (int k = 0; k < 9; k++) {
            int x = cellX + ((Offset *)&D_08A29840)[k].x;
            if (x < 0 || x > collisionMesh->width - 1)
                continue;
            int z = cellZ + ((Offset *)&D_08A29840)[k].z;
            if (z < 0 || z > collisionMesh->depth - 1)
                continue;
            {
                Cell *cell =
                    &((Cell *)collisionMesh->cells)[z * collisionMesh->width + cellX + ((Offset *)&D_08A29840)[k].x];
                for (int j = 0; j < cell->n; j++) {
                    CollisionTriangle *triangle = &((CollisionTriangle *)collisionMesh->triangles)[cell->tris[j]];
                    Vec3WA cr, e, f;
                    if ((((Group *)collisionMesh->groups)[triangle->group].attrs[triangle->attributes] & mask) ==
                            mask ||
                        !mask) {
                        tri[0] = verts[triangle->vertices[0]];
                        tri[1] = verts[triangle->vertices[1]];
                        tri[2] = verts[triangle->vertices[2]];
                        normal = ((Vec3WA *)collisionMesh->normals)[cell->tris[j]];
                        if (matrix) {
                            for (int i = 0; i < 3; i++)
                                Transform(&tri[i], (const M4 *)matrix);
                            Sub(e, tri[0], tri[1]);
                            Vec3WA *pe = &e;
                            Sub(f, tri[0], tri[2]);
                            Vec3WA *pf = &f;
                            Vec3WA *pc = &cr;
                            Vfpu_Vec3Cross(&cr, &e, &f);
                            normal = cr;
                            Normalize(cr, normal);
                            normal = cr;
                        }
                        if (Geom_SegmentVsPolygon((Vec3Copy *)&hit, a, b, tri, &normal, 3) && hit.w < out->w) {
                            *out = hit;
                            result = triangle;
                            if (attr)
                                *attr = ((Group *)collisionMesh->groups)[triangle->group].attrs[triangle->attributes];
                            if (outNormal)
                                *outNormal = normal;
                        }
                    }
                }
            }
        }
    } else {
        for (int k = 0; k < collisionMesh->triCount; k++) {
            CollisionTriangle *triangle = &((CollisionTriangle *)collisionMesh->triangles)[k];
            Vec3WA cr, e, f;
            int at = ((Group *)collisionMesh->groups)[triangle->group].attrs[triangle->attributes];
            at &= mask;
            if (at != mask && mask)
                continue;
            {
                tri[0] = verts[triangle->vertices[0]];
                tri[1] = verts[triangle->vertices[1]];
                tri[2] = verts[triangle->vertices[2]];
                normal = ((Vec3WA *)collisionMesh->normals)[k];
                if (matrix) {
                    for (int i = 0; i < 3; i++)
                        Transform(&tri[i], (const M4 *)matrix);
                    Sub(e, tri[0], tri[1]);
                    Vec3WA *pe = &e;
                    Sub(f, tri[0], tri[2]);
                    Vec3WA *pf = &f;
                    Vec3WA *pc = &cr;
                    Vfpu_Vec3Cross(&cr, &e, &f);
                    normal = cr;
                    Normalize(cr, normal);
                    normal = cr;
                }
                if (Geom_SegmentVsPolygon((Vec3Copy *)&hit, a, b, tri, &normal, 3) && hit.w < out->w) {
                    *out = hit;
                    result = triangle;
                    if (attr)
                        *attr = ((Group *)collisionMesh->groups)[triangle->group].attrs[triangle->attributes];
                    if (outNormal)
                        *outNormal = normal;
                }
            }
        }
    }
    return result;
}

CollisionTriangle *CollisionData_SphereCast(CollisionMesh *collisionMesh, Vec3WA *a, int mask, int useGrid, Vec4A *out,
    Vec3WA *outNormal, int *count, Mat4 *matrix, float radius)
{
    Vec4A hit;
    Vec3WA tri[3];
    int j;
    int mode = 2;
    Vec3WA *verts = ((Vec3WA *)collisionMesh->vertices);
    CollisionTriangle *result = 0;
    out->w = -99999.9f;
    if (useGrid) {
        int cellX = (int)(a->x - collisionMesh->originX) / 3;
        int cellZ = (int)(a->z - collisionMesh->originZ) / 3;
        for (int k = 0; k < 9; k++) {
            int x = cellX + ((Offset *)&D_08A29840)[k].x;
            int z = cellZ + ((Offset *)&D_08A29840)[k].z;
            if (x >= 0 && x <= collisionMesh->width - 1 && z >= 0 && z <= collisionMesh->depth - 1) {
                Cell *cell =
                    &((Cell *)collisionMesh->cells)[z * collisionMesh->width + cellX + ((Offset *)&D_08A29840)[k].x];
                for (j = 0; j < cell->n; j++) {
                    CollisionTriangle *triangle = &((CollisionTriangle *)collisionMesh->triangles)[cell->tris[j]];
                    Vec3WA n, cr, e, f;
                    if ((((Group *)collisionMesh->groups)[triangle->group].attrs[triangle->attributes] & mask) ==
                            mask ||
                        !mask) {
                        tri[0] = verts[triangle->vertices[0]];
                        tri[1] = verts[triangle->vertices[1]];
                        tri[2] = verts[triangle->vertices[2]];
                        n = ((Vec3WA *)collisionMesh->normals)[cell->tris[j]];
                        if (matrix) {
                            for (int i = 0; i < 3; i++)
                                Transform(&tri[i], (const M4 *)matrix);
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
                        int hitMode, prevMode;
                        hitMode = Geom_SphereVsPolygon(&hit, a, tri, &n, 3, prevMode = mode, radius);
                        if (hitMode) {
                            int best = 0;
                            if (hitMode == 2 && prevMode == 1)
                                continue;
                            if (hitMode == 1 && prevMode == 2)
                                best = 1;
                            else if (hit.w > out->w)
                                best = 1;
                            if (best) {
                                mode = hitMode;
                                *out = hit;
                                result = triangle;
                                if (outNormal)
                                    *outNormal = n;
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
            CollisionTriangle *triangle = &((CollisionTriangle *)collisionMesh->triangles)[j];
            Vec3WA n, cr, e, f;
            if ((((Group *)collisionMesh->groups)[triangle->group].attrs[triangle->attributes] & mask) == mask ||
                !mask) {
                tri[0] = verts[triangle->vertices[0]];
                tri[1] = verts[triangle->vertices[1]];
                tri[2] = verts[triangle->vertices[2]];
                n = ((Vec3WA *)collisionMesh->normals)[j];
                if (matrix) {
                    for (int i = 0; i < 3; i++)
                        Transform(&tri[i], (const M4 *)matrix);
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
                int hitMode, prevMode;
                hitMode = Geom_SphereVsPolygon(&hit, a, tri, &n, 3, prevMode = mode, radius);
                if (!hitMode)
                    continue;
                int best = 0;
                if (hitMode == 2 && prevMode == 1)
                    continue;
                {
                    if (hitMode == 1 && prevMode == 2)
                        best = 1;
                    else if (hit.w > out->w)
                        best = 1;
                    if (best) {
                        mode = hitMode;
                        *out = hit;
                        result = triangle;
                        if (outNormal)
                            *outNormal = n;
                    }
                    if (count)
                        (*count)++;
                }
            }
        }
    }
    return result;
}
