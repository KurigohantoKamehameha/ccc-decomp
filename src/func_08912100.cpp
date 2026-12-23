struct Vec3 { float x, y, z; };
struct __attribute__((aligned(16))) Vec4 { float x, y, z, w; };
struct __attribute__((aligned(16))) Mat4 { float m[4][4]; };
struct Mgr { char p0[0x19C20]; Mat4 view; };
extern "C" {
void *memcpy(void *, const void *, unsigned);
void func_08998BD4(Vec4 *, const Mat4 *, const Vec4 *);
float Vfpu_Sqrtf(float);
void func_08998A9C(Vec4 *, const Vec4 *);
void func_089123AC(Mgr *, int, int);
void func_089124B0(Mgr *, int, int);
}
template<class T> inline T Min(const T &v, const T &hi) { T r = v; if (hi < r) r = hi; return r; }
template<class T> inline T Clamp(T v, const T &lo, const T &hi) { T r = lo; if (r <= v) r = Min(v, hi); return r; }
inline Vec4 Normalize(const Vec4 &v) { Vec4 r; func_08998A9C(&r, &v); r.w = 0.0f; return r; }
inline void Set(Vec4 &v, float x, float y, float z, float w) { v.x = x; v.y = y; v.z = z; v.w = w; }
extern "C" void func_08912100(Mgr *mgr, int h, const Vec3 *pos, float near, float far, float volNear, float volFar) {
    if (!h) return;
    Vec4 d;
    Vec4 in;
    Vec4 *pin = &in;
    Mat4 m;
    Set(in, pos->x, pos->y, pos->z, 1.0f);
    memcpy(&m, &mgr->view, sizeof(m));
    func_08998BD4(&d, &m, pin);
    d.w = 0.0f;
    float dist = Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
    float c = Clamp(dist, near, far);
    dist = Min(dist, far);
    float vol = far == near ? volNear : (c - near) / (far - near) * (volFar - volNear) + volNear;
    d.y = 0.0f;
    d = Normalize(d);
    vol *= 127.0f;
    if (d.z < 0.0f) vol *= (d.z + 1.0f) * 0.5f + 0.5f;
    float pan = 64.0f;
    if (d.x != 0.0f) {
        if (d.x > 0.0f) pan -= dist / far * 64.0f;
        else pan += dist / far * 64.0f;
    }
    func_089123AC(mgr, h, (int)vol);
    func_089124B0(mgr, h, (int)pan);
}
