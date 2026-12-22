struct __attribute__((aligned(16))) V { float x, y, z; int w; };
struct __attribute__((aligned(16))) V4 { float x, y, z, w; };
struct __attribute__((aligned(16))) V3 { float x, y, z; };
extern "C" { void Vfpu_Vec3Sub(V3 *, const V *, const V *); float func_08999498(float); float func_089991EC(float); }
inline void Copy(V &o, const V3 &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline void Sub(V &o, const V &a, const V &b) { V3 r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); }
inline float Len(const V &v) { return func_08999498(v.x * v.x + v.y * v.y + v.z * v.z); }
struct Ent { int f0; unsigned char on; char p[3]; float a; char q[0xC]; V *pos; };
struct Cell { int n; int idx[6]; };
struct Grid { char p[0x24]; short w, h; float ox, oz; };
struct Map { int f0; Grid *grid; void *res; int fC, f10; Ent *ents; int f18, f1C; Cell *cells; };
struct Fld { int f0, f4, f8; Map *map; };
struct GS { int f0, flags; };
extern "C" { extern GS g_GameState; int func_08968354(int); int func_088F5A58(void *); void func_0895EB54(Fld *); }
extern "C" void func_08963640(Fld *o, V *pos, float size)
{
    V d;
    V t;
    V *pt = &t;
    if ((g_GameState.flags & 0x40) && pos && o->map && o->map->res) {
        Grid *g = o->map->grid;
        int cx = (int)((pos->x - g->ox) / size);
        float oz = g->oz; int cz = (int)((pos->z - oz) / size);
        int w = g->w;
        int h = g->h;
        int r = 8;
        int x0, x1, z0, z1;
        if (func_08968354(0x80000)) r = 16;
        int cnt = func_088F5A58(o->map->res);
        func_0895EB54(o);
        if (cnt >= 11) {
            x0 = cx - r;
            if (x0 < 0) x0 = 0;
            x1 = cx + r;
            if (x1 >= w) x1 = w;
            z0 = cz - r;
            if (z0 < 0) z0 = 0;
            z1 = cz + r;
            if (z1 >= h) z1 = h;
        } else {
            x0 = 0;
            w = 1;
            x1 = 1;
            z0 = 0;
            z1 = 1;
        }
        Cell *cells = o->map->cells;
        Ent *ents = o->map->ents;
        if (cells && ents) {
            int n = func_088F5A58(o->map->res);
            float zero = 0.0f;
            float dist = 15.0f;
            if (func_08968354(0x80000)) dist = 30.0f;
            if (n < 11) {
                for (int i = 0; i < n; i++) ents[i].a = 1.0f;
            } else {
                for (int z = z0; z < z1; z++) {
                    for (int x = x0; x < x1; x++) {
                        int at = z * w + x; Cell *c = cells + at;
                        int num = c->n;
                        for (int k = 0; k < num; k++) {
                            Ent *e = &ents[c->idx[k]];
                            e->on = 1;
                            if (e->pos) {
                                Sub(t, *e->pos, *pos);
                                d = t;
                                d.y = zero;
                                float len = func_089991EC(Len(d));
                                if (dist <= len) { len -= dist; if (!(len < 5.0f)) { len = 1.0f - (len - 5.0f) / 5.0f; e->a = len; if (len < zero) e->a = zero; } else { e->a = 1.0f; } } else { e->a = 1.0f; }
                            }
                        }
                    }
                }
            }
        }
    }
}
