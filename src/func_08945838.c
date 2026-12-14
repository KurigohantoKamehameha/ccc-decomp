struct V { float x, y, z; };
struct O { int a; signed char flags; char p5[3]; float scale; struct V fC; struct V f18; };
extern float D_08AEFED4;
void *func_08944534(struct O *, int, int, float); float func_08944270(struct O *, int, int);
void func_0894577C(struct O *, struct V *, int, int, void *, float);
void Vfpu_Vec3Add(struct V *, struct V *, struct V *);
void Vfpu_Vec3Scale(struct V *, struct V *, float);
void func_08945838(struct O *o, int k)
{
    void *e = func_08944534(o, k, 0x14, D_08AEFED4);
    float f;
    if (!e) return;
    f = func_08944270(o, k, 0x14);
    if (f == 0.0f) return;
    func_0894577C(o, &o->f18, k, 0x14, e, f);
    if (o->flags & 8) Vfpu_Vec3Add(&o->f18, &o->f18, &o->fC);
    if (o->scale != 0.0f) Vfpu_Vec3Scale(&o->f18, &o->f18, o->scale);
}
