typedef struct __attribute__((aligned(16))) {
    float m[4][4];
} Mat4;
typedef struct __attribute__((aligned(16))) {
    float x, y, z, w;
} Vec4;
typedef struct {
    float x, y, z;
} Vec3;
typedef struct {
    int f00;
    int x;
    int y;
    int w;
    int h;
} Cam;
extern void *Camera_GetView(Cam *);
extern void *Camera_GetProjection(Cam *);
extern void *memcpy(void *, const void *, unsigned int);
extern void func_08998BD4(Vec4 *, Mat4 *, Vec4 *);
extern void Vfpu_Mat4Identity(Mat4 *);
static inline void xform(Vec3 *v, Mat4 *m) {
    Vec4 out, in;
    in.x = v->x;
    in.y = v->y;
    in.z = v->z;
    in.w = 1.0f;
    func_08998BD4(&out, m, &in);
    if (out.w != 0.0f) {
        v->x = out.x / out.w;
        v->y = out.y / out.w;
        v->z = out.z / out.w;
    } else {
        v->x = out.x;
        v->y = out.y;
        v->z = out.z;
    }
}
Vec3 *func_088F3328(Cam *cam, Vec3 *dst, Vec3 *src) {
    Mat4 m;
    Vec3 v;
    Vec3 *pv = &v;
    v.x = src->x;
    v.y = src->y;
    v.z = src->z;
    memcpy(&m, Camera_GetView(cam), 0x40);
    xform(&v, &m);
    memcpy(&m, Camera_GetProjection(cam), 0x40);
    xform(&v, &m);
    Vfpu_Mat4Identity(&m);
    m.m[0][0] = cam->w * 0.5f;
    m.m[1][1] = -cam->h * 0.5f;
    m.m[3][0] = cam->w * 0.5f;
    m.m[3][1] = cam->h * 0.5f;
    xform(&v, &m);
    dst->x = v.x + cam->x;
    dst->y = v.y + cam->y;
    dst->z = v.z;
    return dst;
}
