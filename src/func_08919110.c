typedef struct Vec3 {
    float x, y, z;
} Vec3;
typedef struct Grid {
    char pad0[0x10];
    float ox;
    float oz;
} Grid;
void func_08919110(Grid *g, Vec3 *in, Vec3 *out) {
    int ix, iz;
    if (g == 0) {
        return;
    }
    ix = (int)((in->x - g->ox) * 0.25f);
    iz = (int)((in->z - g->oz) * 0.25f);
    out->x = (ix << 2) + g->ox + 2.0f;
    out->y = 0.0f;
    out->z = (iz << 2) + g->oz + 2.0f;
}
