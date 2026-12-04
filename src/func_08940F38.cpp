extern "C" {

typedef struct Vec3 {
    float x, y, z;
} Vec3;
typedef struct RandBox {
    float f0;
    float f4;
} RandBox;
void func_08940EAC(Vec3 *, Vec3 *);
float func_08946E0C(Vec3 *);
float func_08946C30(void);
void func_08940F38(Vec3 *out, RandBox *in) {
    float r = in->f0;
    float d = r * 2.0f;
    Vec3 box;
    float r2;
    box.z = d;
    box.y = d;
    box.x = d;
    r2 = r * r;
    do {
        func_08940EAC(out, &box);
    } while (func_08946E0C(out) > r2);
    out->y = func_08946C30() * in->f4;
}

}
