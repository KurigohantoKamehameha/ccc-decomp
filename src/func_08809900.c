struct V4 { float x, y, z, w; };
struct M { float m[16]; };
struct Q { char p[8]; float f8; };
struct O { char p[0x1E0]; struct M f1E0; char q[0x948 - 0x220]; struct Q *f948; char r[0xA60 - 0x94C]; float fA60; };
void *memcpy(void *, const void *, unsigned int); void Vfpu_Mat4Identity(struct M *); void Vfpu_Mat4Mul(struct M *, struct M *, struct M *);
void func_08809900(struct M *out, struct O *o){ struct M m; struct V4 s; struct M r; float k; memcpy(&m, &o->f1E0, 0x40); k = o->f948->f8 * o->fA60; s.w = 1.0f; s.x = k; s.y = k; s.z = k; Vfpu_Mat4Identity(&r); r.m[0] = s.x; r.m[5] = s.y; r.m[10] = s.z; Vfpu_Mat4Mul(&m, &m, &r); *out = m; }
