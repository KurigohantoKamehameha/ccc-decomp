typedef struct __attribute__((aligned(16))) V4 { float x, y, z; int w; } V4;
typedef struct __attribute__((aligned(16))) M { float m[16]; } M;
typedef struct Cell { int n; int *idx; } Cell;
typedef struct Tri { int a, b, c, d, e; } Tri;
typedef struct Off { int x, z; } Off;
typedef struct Grid { char p0[0x14]; Cell *cells; Tri *tris; V4 *pts; char p20[4]; short w, h; float ox, oz; } Grid;
typedef struct Map { char p0[0x10]; char cam[0x2D4]; void *tex; } Map;
typedef struct Act { char p0[0x30]; float x, y, z; } Act;
typedef struct Sys { char p0[0x30]; int color; } Sys;
extern "C" {
extern Off D_08A29888[21];
void Vfpu_Mat4Identity(M *);
M *Camera_GetProjection(void *);
M *Camera_GetView(void *);
void Vfpu_Mat4Mul(M *, M *, M *);
void sceGuSetMatrix(int, M *);
void func_0899728C(int, int, int, int, void *);
Sys *func_08961B3C(void);
void func_088F8F34(V4 *, int, unsigned int);
}
extern "C"
void func_088FA5F8(Map *o, Grid *g, int *seen, int unused, Act *a, float alpha)
{
    V4 v[3];
    M m;
    M bias;
    V4 *pts = g->pts;
    int gx, gz;
    int i, k;
    if (o->tex) {
        M *proj;
        Vfpu_Mat4Identity(&bias);
        bias.m[0] = 0.5f;
        bias.m[5] = -0.5f;
        bias.m[8] = 0.5f;
        bias.m[9] = 0.5f;
        proj = Camera_GetProjection(o->cam);
        M *view = Camera_GetView(o->cam); Vfpu_Mat4Mul(&m, proj, view);
        Vfpu_Mat4Mul(&m, &bias, &m);
        sceGuSetMatrix(3, &m);
        Vfpu_Mat4Identity(&m);
        sceGuSetMatrix(2, &m);
        func_0899728C(0, 0x40, 0x20, 0x40, o->tex);
        int px = (int)a->x;
        int pz = (int)a->z;
        gx = (int)((float)px - g->ox);
        gz = (int)((float)pz - g->oz);
        for (i = 0; i < 21; i++) {
            int x = gx + D_08A29888[i].x;
            int z;
            Cell *c;
            if (x < 0) continue;
            if (x > g->w - 1) continue;
            z = gz + D_08A29888[i].z;
            if (z < 0) continue;
            if (z > g->h - 1) continue;
            c = &g->cells[z * g->w + gx + D_08A29888[i].x];
            for (k = 0; k < c->n; k++) seen[c->idx[k]] = 0;
        }
        {
            for (i = 0; i < 21; i++) {
                int x = gx + D_08A29888[i].x;
                int z;
                Cell *c;
                if (x < 0) continue;
                if (x > g->w - 1) continue;
                z = gz + D_08A29888[i].z;
                if (z < 0) continue;
                if (z > g->h - 1) continue;
                c = &g->cells[z * g->w + gx + D_08A29888[i].x];
                for (k = 0; k < c->n; k++) {
                    int id = c->idx[k];
                    Tri *t = &g->tris[id];
                    if (seen[id] == 0) {
                        int col;
                        seen[id] = 1;
                        v[0] = pts[t->c];
                        v[1] = pts[t->b];
                        v[2] = pts[t->a];
                        v[0].y += 0.01f;
                        v[1].y += 0.01f;
                        v[2].y += 0.01f;
                        col = func_08961B3C()->color;
                        func_088F8F34(v, -1, ((int)(alpha * 255.0f) & 0xFF) << 24 | (col >> 16 & 0xFF) << 16 | (col >> 8 & 0xFF) << 8 | (col & 0xFF));
                    }
                }
            }
        }
    }
}
