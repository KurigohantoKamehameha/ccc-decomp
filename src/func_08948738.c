struct V { float x, y, z; };
struct O { char p[0x80]; char f80[0xF8]; struct V f178; };
void func_08999854(float *, void *); void func_08946F6C(struct V *, struct V *, float *); void Vfpu_Vec3Scale(struct V *, struct V *, float);
void func_08948738(struct O *o, struct V *out, float s){ float m[16]; struct V v; func_08999854(m, o->f80); func_08946F6C(&v, &o->f178, m); Vfpu_Vec3Scale(out, &v, s); }
