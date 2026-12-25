#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/vec.h"
#include "game/shadow.h"
#include "game/collision.h"
#include "game/psp_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/shadow_funcs.h"
#include "game/camera_funcs.h"

typedef struct Cell {
    int n;
    int *idx;
} Cell;

typedef struct Tri {
    int a, b, c, d, e;
} Tri;

typedef struct Off {
    int x, z;
} Off;

typedef struct Act {
    char p0[0x30];
    float x, y, z;
} Act;

extern "C" {
extern Off D_08A29888[21];
}

void Shadow_DrawOnGround(Shadow *shadow, CollisionMesh *collisionMesh, int *seen, int unused, void *a, float alpha)
{
    Vec3WA v[3];
    Mat4A m;
    Mat4A bias;
    Vec3WA *pts = ((Vec3WA *)collisionMesh->vertices);
    int gx, gz;
    int i, k;
    if (shadow->texture) {
        Mat4A *proj;
        Vfpu_Mat4Identity(&bias);
        bias.m[0] = 0.5f;
        bias.m[5] = -0.5f;
        bias.m[8] = 0.5f;
        bias.m[9] = 0.5f;
        proj = (Mat4A *)Camera_GetProjection(&shadow->camera);
        Mat4A *view = (Mat4A *)Camera_GetView(&shadow->camera);
        Vfpu_Mat4Mul(&m, proj, view);
        Vfpu_Mat4Mul(&m, &bias, &m);
        sceGuSetMatrix(3, &m);
        Vfpu_Mat4Identity(&m);
        sceGuSetMatrix(2, &m);
        sceGuTexImage(0, 0x40, 0x20, 0x40, shadow->texture);
        int px = (int)((Act *)a)->x;
        int pz = (int)((Act *)a)->z;
        gx = (int)((float)px - collisionMesh->originX);
        gz = (int)((float)pz - collisionMesh->originZ);
        for (i = 0; i < 21; i++) {
            int x = gx + D_08A29888[i].x;
            int z;
            Cell *cell;
            if (x < 0)
                continue;
            if (x > collisionMesh->width - 1)
                continue;
            z = gz + D_08A29888[i].z;
            if (z < 0)
                continue;
            if (z > collisionMesh->depth - 1)
                continue;
            cell = &((Cell *)collisionMesh->cells)[z * collisionMesh->width + gx + D_08A29888[i].x];
            for (k = 0; k < cell->n; k++)
                seen[cell->idx[k]] = 0;
        }
        {
            for (i = 0; i < 21; i++) {
                int x = gx + D_08A29888[i].x;
                int z;
                Cell *cell;
                if (x < 0)
                    continue;
                if (x > collisionMesh->width - 1)
                    continue;
                z = gz + D_08A29888[i].z;
                if (z < 0)
                    continue;
                if (z > collisionMesh->depth - 1)
                    continue;
                cell = &((Cell *)collisionMesh->cells)[z * collisionMesh->width + gx + D_08A29888[i].x];
                for (k = 0; k < cell->n; k++) {
                    int id = cell->idx[k];
                    Tri *triangle = &((Tri *)collisionMesh->triangles)[id];
                    if (seen[id] == 0) {
                        int col;
                        seen[id] = 1;
                        v[0] = pts[triangle->c];
                        v[1] = pts[triangle->b];
                        v[2] = pts[triangle->a];
                        v[0].y += 0.01f;
                        v[1].y += 0.01f;
                        v[2].y += 0.01f;
                        col = BgField_GetLight()->shadowColor;
                        Shadow_DrawTriangle((Vec4 *)v, -1,
                            ((int)(alpha * 255.0f) & 0xFF) << 24 | (col >> 16 & 0xFF) << 16 | (col >> 8 & 0xFF) << 8 |
                                (col & 0xFF));
                    }
                }
            }
        }
    }
}
