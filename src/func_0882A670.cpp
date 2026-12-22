struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
extern "C" {
void Vfpu_Vec3Sub(V *, const V *, const V *);
void Vfpu_Vec3Add(V *, const V *, const V *);
void Vfpu_Vec3Scale(V *, const V *, float);
float Vfpu_Sqrtf(float);
}
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
inline V operator-(const V &a, const V &b) { V o; V r; Vfpu_Vec3Sub(&r, &a, &b); Copy(o, r); return o; }
inline V operator+(const V &a, const V &b) { V o; V r; Vfpu_Vec3Add(&r, &a, &b); Copy(o, r); return o; }
inline V operator*(const V &a, float k) { V o; V r; Vfpu_Vec3Scale(&r, &a, k); Copy(o, r); return o; }
inline float Len(const V &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
inline void operator+=(V &a, const V &b) { a = a + b; }
inline void operator*=(V &a, float k) { a = a * k; }
struct Point { float x, y, z; };
struct Actor { char p00[0x50]; float f50; char p54[0x2F0]; int f344; char p348[0x28]; V goal; char p380[0x20]; int path, from, to; };
extern "C" {
const Point *func_089683F0(int, int *);
void Actor_GetPos(Actor *, V *);
void *func_089617B4(void);
int func_08918F5C(void *, const V *, const V *);
int func_08918E2C(void *, const V *, const V *);
void func_08919094(V *, int);
void func_08919110(void *, const V *, V *);
inline void Set(V &v, const Point &p) { v.x = p.x; v.y = p.y; v.z = p.z; }
void func_0882A670(Actor *a)
{
    V pos, goal, d;
    int count;
    int mask = 0;
    if (a->path != -1) {
        const Point *pts = func_089683F0(a->path, &count);
        if (pts) {
            float reach = a->f50 + 0.1f;
            if (a->to == -1)
                Set(goal, a->from[pts]);
            else
                Set(goal, a->to[pts]);
            Actor_GetPos(a, &pos);
            d = pos - goal;
            d.y = 0.0f;
            int cells = func_08918F5C(func_089617B4(), &pos, &goal);
            if (cells >= 4)
                mask = func_08918E2C(func_089617B4(), &pos, &goal);
            if (Len(d) <= reach || (cells >= 4 && !mask)) {
                if (a->to != -1)
                    a->from = a->to;
                else
                    a->to = a->from;
                a->to++;
                if (a->to >= count) {
                    a->to = 0;
                    a->f344 |= 4;
                }
            } else if (a->to == -1 && cells >= 4 && mask) {
                V dir, cell;
                func_08919094(&dir, mask);
                goal = dir;
                goal *= 4.0f;
                func_08919110(func_089617B4(), &pos, &cell);
                goal += cell;
            }
            a->goal = goal;
        }
    }
}
}
