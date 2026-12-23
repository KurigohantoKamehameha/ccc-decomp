typedef struct G { char p0[8]; int w; int h; float ox; float oz; int *cells; short **tbl; } G;
int NavGrid_GetDirection(G *g, float *a, float *b)
{
    int x0, z0, x1, z1, c0, c1;
    if (g) {
        x0 = (int)((a[0] - g->ox) * 0.25f);
        z0 = (int)((a[2] - g->oz) * 0.25f);
        x1 = (int)((b[0] - g->ox) * 0.25f);
        z1 = (int)((b[2] - g->oz) * 0.25f);
        if (x0 >= 0 && x0 < g->w && z0 >= 0 && z0 < g->h && x1 >= 0 && x1 < g->w && z1 >= 0 && z1 < g->h) {
            c0 = g->cells[z0 * g->w + x0];
            if (c0 != -1) {
                c1 = g->cells[z1 * g->w + x1];
                if (c1 != -1) return g->tbl[c0][c1] & 0xF;
            }
        }
    }
    return 0;
}
