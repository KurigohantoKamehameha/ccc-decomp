struct __attribute__((aligned(16))) Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float a, float b, float c) { x = a; y = b; z = c; }
    Vec3(const Vec3 &v) { x = v.x; y = v.y; z = v.z; }
};
struct Model { char pad00[0x10]; float x, y, z; };
struct Handle { Model *model; };
struct FieldObj { char pad00[0x4C]; Handle *vars; char pad50[0x120]; Vec3 position; char pad180[0x80]; int moveTime, moveDuration; char pad208[8]; Vec3 moveFrom; Vec3 moveTo; };
extern "C" void Model_BuildMatrix(Model *);
static inline void SetPos(Model *m, const Vec3 *v) { if (v) { m->x = v->x; m->y = v->y; m->z = v->z; } }
extern "C" void FieldObj_SetPos(FieldObj *o, Vec3 v) {
    if (o->vars->model) {
        o->moveFrom = o->moveTo = Vec3(0.0f, 0.0f, 0.0f);
        o->moveTime = 0; o->moveDuration = 0;
        Model *m = o->vars->model;
        o->position = v;
        SetPos(m, &v);
        Model_BuildMatrix(m);
    }
}
