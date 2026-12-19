typedef struct __attribute__((aligned(16))) {
    float x, y, z, w;
} Vec4;
typedef struct __attribute__((aligned(16))) {
    Vec4 r0, r1, r2, r3;
} Mat4;
typedef struct {
    char pad00[0x20];
    float f20, f24, f28, f2C;
    float f30, f34, f38, f3C;
    float f40, f44, f48, f4C;
    char pad50[0xD0];
    Mat4 f120;
} Cam;
extern void func_08998A10(Vec4 *, Vec4 *, Vec4 *);
extern void func_08998A9C(Vec4 *, Vec4 *);
extern void func_08998A4C(Vec4 *, Vec4 *, Vec4 *);
extern void func_08919E88(Mat4 *, Mat4 *);
extern void *memcpy(void *, const void *, unsigned int);
static inline Vec4 vsub(Vec4 *a, Vec4 *b) {
    Vec4 r;
    func_08998A10(&r, a, b);
    return r;
}
static inline Vec4 vnorm(Vec4 *v) {
    Vec4 r;
    func_08998A9C(&r, v);
    r.w = 0.0f;
    return r;
}
static inline void build_axes(Mat4 *m, Vec4 *xTmp, Vec4 *zAxis) {
    Vec4 *p = &m->r0;
    Vec4 *r2;
    func_08998A9C(p, xTmp);
    m->r0.w = 0.0f;
    r2 = p + 2;
    func_08998A9C(r2, zAxis);
    r2->w = 0.0f;
    func_08998A4C(p + 1, r2, p);
}
static inline void minv(Mat4 *m) {
    Mat4 r;
    func_08919E88(&r, m);
    *m = r;
}
void *func_088F2F2C(Cam *cam) {
    Vec4 t0;
    Vec4 eye;
    Vec4 at;
    Vec4 up;
    Vec4 zAxis;
    Mat4 mat;
    Vec4 xTmp;
    eye.x = cam->f20;
    eye.y = cam->f24;
    eye.z = cam->f28;
    eye.w = 1.0f;
    at.x = cam->f30;
    at.y = cam->f34;
    at.z = cam->f38;
    at.w = 1.0f;
    up.x = cam->f40;
    up.y = cam->f44;
    up.z = cam->f48;
    up.w = 1.0f;
    zAxis = vnorm((t0 = vsub(&at, &eye), &t0));
    func_08998A4C(&xTmp, &up, &zAxis);
    build_axes(&mat, &xTmp, &zAxis);
    mat.r3 = eye;
    minv(&mat);
    memcpy(&cam->f120, &mat, 0x40);
    return &cam->f120;
}
