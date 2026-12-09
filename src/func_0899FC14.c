struct V4 { float x, y, z; int w; };
void Vfpu_Vec3Add(struct V4 *, struct V4 *, struct V4 *);
struct V4 *func_0899FC14(struct V4 *a, struct V4 *b){ struct V4 r, t; Vfpu_Vec3Add(&t, a, b); r.x = t.x; r.y = t.y; r.z = t.z; *a = r; return a; }
