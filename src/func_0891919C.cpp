extern "C" {
typedef struct Vec { float x, y, z; } Vec;
typedef struct Grid { int p0, p4, w, h; float ox, oz; int *cells; short **dist; } Grid;
int rand(void);
static inline unsigned short Next(unsigned int *a) {
    int p = 0;
    p = 0x269EC3;
    *a = *a * 0x343FD + p;
    return (*a >> 16) & 0x7FFF;
}
int func_0891919C(Grid *g, Vec *pos, int r, Vec *out) {
    int list[25];
    unsigned int seed;
    unsigned int *ps = &seed;
    int best;
    int n, i, j, x, z, c, d, lo, e, hi;
    if (!g) return 0;
    x = (int)((pos->x - g->ox) * 0.25f);
    z = (int)((pos->z - g->oz) * 0.25f);
    if (x < 0 || x >= g->w || z < 0 || z >= g->h) return 0;
    lo = -r;
    hi = r;
    e = r;
    n = 0;
    for (i = -r; i < e; i++) {
        int k = i + z;
        if (k < 0 || k >= g->h) continue;
        for (j = lo; j < hi; j++) {
            int s = j + x, at;
            if (s < 0 || s >= g->w) continue;
            at = s + k * g->w;
            if ((i || j) && i != 1 && j != 1 && g->cells[at] != -1) {
                list[n] = at;
                n++;
            }
        }
    }
    { int at = z * g->w + x; c = g->cells[at]; }
    if (c == -1) return 0;
    best = -1;
    d = 9999999;
    for (i = 0; i < n; i++) {
        int k = g->cells[list[i]], take;
        if (k == -1) continue;
        take = 0;
#define DIST ((int)((unsigned int)(g->dist[c][k] & 0xFFF0) >> 4))
        if (DIST >= d && DIST < 4) {
            seed = rand(); if (Next(&seed) % 10 < 5) take = 1;
        }
        if (DIST < d) take = 1;
        if (take) { best = list[i]; d = DIST; }
    }
    if (best == -1) return 0;
    out->x = (best % g->w) * 4 + g->ox + 2.0f;
    out->y = 0.0f;
    out->z = (best / g->w) * 4 + g->oz + 2.0f;
    return 1;
}
}
