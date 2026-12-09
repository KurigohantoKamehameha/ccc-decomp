struct V3 { float x, y, z; };
struct V4 { float x, y, z, w; };
void func_08998BD4(struct V4 *, void *, struct V4 *);
struct V3 *func_08925010(struct V3 *o, void *m, struct V3 *v){ struct V4 r, t; t.x = v->x; t.y = v->y; t.z = v->z; t.w = 1.0f; func_08998BD4(&r, m, &t); if (r.w != 0.0f) { o->x = r.x / r.w; o->y = r.y / r.w; o->z = r.z / r.w; } else { o->x = r.x; o->y = r.y; o->z = r.z; } return o; }
