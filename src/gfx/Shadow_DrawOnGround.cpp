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

void Shadow_DrawOnGround(Shadow *shadow, CollisionMesh *collisionMesh, int *seen, int unused, void *actor, float alpha)
{
    Vec3WA v[3];
    Mat4A matrix;
    Mat4A bias;
    Vec3WA *vertices = ((Vec3WA *)collisionMesh->vertices);
    int gridX, gridZ;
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
        Vfpu_Mat4Mul(&matrix, proj, view);
        Vfpu_Mat4Mul(&matrix, &bias, &matrix);
        sceGuSetMatrix(3, &matrix);
        Vfpu_Mat4Identity(&matrix);
        sceGuSetMatrix(2, &matrix);
        sceGuTexImage(0, 0x40, 0x20, 0x40, shadow->texture);
        int px = (int)((Act *)actor)->x;
        int pz = (int)((Act *)actor)->z;
        gridX = (int)((float)px - collisionMesh->originX);
        gridZ = (int)((float)pz - collisionMesh->originZ);
        for (i = 0; i < 21; i++) {
            int x = gridX + D_08A29888[i].x;
            int z;
            Cell *cell;
            if (x < 0)
                continue;
            if (x > collisionMesh->width - 1)
                continue;
            z = gridZ + D_08A29888[i].z;
            if (z < 0)
                continue;
            if (z > collisionMesh->depth - 1)
                continue;
            cell = &((Cell *)collisionMesh->cells)[z * collisionMesh->width + gridX + D_08A29888[i].x];
            for (k = 0; k < cell->n; k++)
                seen[cell->idx[k]] = 0;
        }
        {
            for (i = 0; i < 21; i++) {
                int x = gridX + D_08A29888[i].x;
                int z;
                Cell *cell;
                if (x < 0)
                    continue;
                if (x > collisionMesh->width - 1)
                    continue;
                z = gridZ + D_08A29888[i].z;
                if (z < 0)
                    continue;
                if (z > collisionMesh->depth - 1)
                    continue;
                cell = &((Cell *)collisionMesh->cells)[z * collisionMesh->width + gridX + D_08A29888[i].x];
                for (k = 0; k < cell->n; k++) {
                    int triIndex = cell->idx[k];
                    Tri *triangle = &((Tri *)collisionMesh->triangles)[triIndex];
                    if (seen[triIndex] == 0) {
                        int color;
                        seen[triIndex] = 1;
                        v[0] = vertices[triangle->c];
                        v[1] = vertices[triangle->b];
                        v[2] = vertices[triangle->a];
                        v[0].y += 0.01f;
                        v[1].y += 0.01f;
                        v[2].y += 0.01f;
                        color = BgField_GetLight()->shadowColor;
                        Shadow_DrawTriangle((Vec4 *)v, -1,
                            ((int)(alpha * 255.0f) & 0xFF) << 24 | (color >> 16 & 0xFF) << 16 |
                                (color >> 8 & 0xFF) << 8 | (color & 0xFF));
                    }
                }
            }
        }
    }
}
