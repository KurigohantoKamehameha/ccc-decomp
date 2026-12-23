struct __attribute__((aligned(16))) Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float a, float b, float c) { x = a; y = b; z = c; }
    Vec3(const Vec3 &v) { x = v.x; y = v.y; z = v.z; }
};
struct Model { char pad00[0x10]; float x, y, z; };
struct Handle { Model *model; };
struct FieldObj { char pad00[0x4C]; Handle *f4C; char pad50[0x120]; Vec3 f170; char pad180[0x80]; int f200, f204; char pad208[8]; Vec3 f210; Vec3 f220; };
extern "C" void Model_BuildMatrix(Model *);
static inline void SetPos(Model *m, const Vec3 *v) { if (v) { m->x = v->x; m->y = v->y; m->z = v->z; } }
extern "C" void FieldObj_SetPos(FieldObj *o, Vec3 v) {
    if (o->f4C->model) {
        o->f210 = o->f220 = Vec3(0.0f, 0.0f, 0.0f);
        o->f200 = 0; o->f204 = 0;
        Model *m = o->f4C->model;
        o->f170 = v;
        SetPos(m, &v);
        Model_BuildMatrix(m);
    }
}
