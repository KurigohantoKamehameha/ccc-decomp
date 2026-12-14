typedef struct V4 { float x, y, z, w; } V4;
typedef struct M { float m[16]; } M;
void func_08919E88(M *, void *);
void func_08998BD4(V4 *, M *, V4 *);
void *memcpy(void *, const void *, unsigned int);
double sqrt(double);
float func_088F3EC0(V4 *pos, V4 *mn, V4 *mx, void *obj)
{
    float d = 0.0f;
    M m;
    V4 p;
    V4 *pp = &p;
    if (obj) {
        M t;
        V4 o;
        V4 v;
        func_08919E88(&t, obj);
        m = t;
        v.x = pos->x;
        v.y = pos->y;
        v.z = pos->z;
        v.w = 1.0f;
        func_08998BD4(&o, &m, &v);
        if (o.w != 0.0f) {
            p.x = o.x / o.w;
            p.y = o.y / o.w;
            p.z = o.z / o.w;
        } else {
            p.x = o.x;
            p.y = o.y;
            p.z = o.z;
        }
    } else {
        memcpy(pp, pos, sizeof(V4));
    }
    if (p.x < mn->x) d += (p.x - mn->x) * (p.x - mn->x);
    if (p.x > mx->x) d += (p.x - mx->x) * (p.x - mx->x);
    if (p.y < mn->y) d += (p.y - mn->y) * (p.y - mn->y);
    if (p.y > mx->y) d += (p.y - mx->y) * (p.y - mx->y);
    if (p.z < mn->z) d += (p.z - mn->z) * (p.z - mn->z);
    if (p.z > mx->z) d += (p.z - mx->z) * (p.z - mx->z);
    return sqrt(d);
}
