typedef struct V3 { float x, y, z; } V3;
typedef struct O { char p0[4]; signed char flags; char p5[3]; float scale; V3 vel; V3 pos; } O;
typedef struct K { char p0[8]; V3 pos; } K;
void func_089441E8(O *);
K *func_089441FC(int, int, void *);
void func_08944210(O *, int, int);
float func_08946C70(void);
int func_08956144(int);
int func_08956150(int);
float func_0895615C(int);
float func_08956168(int);
float func_08956174(int);
void Vfpu_Vec3Add(V3 *, V3 *, V3 *);
void Vfpu_Vec3Scale(V3 *, V3 *, float);
void func_089467BC(O *o, int e)
{
    K *k;
    func_089441E8(o);
    if (!e) return;
    k = func_089441FC(e, 0x14, 0);
    switch (func_08956144(e)) {
    case 0:
        o->vel.x = 0.0f;
        o->vel.y = 0.0f;
        o->vel.z = func_08946C70() * func_08956174(e);
        break;
    case 2:
        o->vel.x = func_08946C70() * func_0895615C(e);
        o->vel.y = 0.0f;
        o->vel.z = func_08946C70() * func_08956174(e);
        break;
    default:
        o->vel.x = func_08946C70() * func_0895615C(e);
        o->vel.y = func_08946C70() * func_08956168(e);
        o->vel.z = func_08946C70() * func_08956174(e);
        break;
    }
    o->pos = k->pos;
    if (o->vel.x != 0.0f || o->vel.y != 0.0f || o->vel.z != 0.0f) {
        Vfpu_Vec3Add(&o->pos, &o->pos, &o->vel);
        o->flags |= 8;
    }
    if (func_08956150(e)) {
        o->scale = func_08946C70();
        Vfpu_Vec3Scale(&o->pos, &o->pos, o->scale);
    } else {
        o->scale = 0.0f;
    }
    func_08944210(o, e, 0x14);
}
