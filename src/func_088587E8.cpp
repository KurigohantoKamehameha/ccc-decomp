template<class T> inline T Cl(const T &v, const T &lo, const T &hi) { return v < lo ? lo : hi < v ? hi : v; }
extern "C" {
struct __attribute__((aligned(16))) Vec4 { float x, y; int z, w; };
struct Item { unsigned char on; int id; int f8, fC, f10, f14; char p[8]; };
struct S { char p[0x240]; char lay[2][0x60]; char q[0x44C]; Item a[2], b[2]; };
Vec4 func_0885796C(S *, Item *);
inline void SetPos(char *l, const Vec4 &v) { Vec4 *d = (Vec4 *)(l + 0x40); *d = v; }
int Layout_IsMotionStop(void *);
void Layout_PlayMotion(void *, int, int, int);
void func_088560B4(void *, int, int);
void Layout_Update(void *);
void func_088587E8(S *s)
{
    Vec4 pos;
    for (int i = 0; i < 2; i++) {
        if (!s->b[i].on)
            continue;
        bool found = false;
        for (int j = 0; j < 2; j++)
            if (s->a[j].on && s->b[i].id == s->a[j].id)
                found = true;
        int off = 0;
        if (found)
            off = -20;
        s->b[i].f10 = off;
        pos = func_0885796C(s, &s->b[i]);
        SetPos(s->lay[i], pos);
        if (Layout_IsMotionStop(s->lay[i])) {
            if (s->b[i].f14 == -1) {
                s->b[i].on = 0;
            } else {
                s->b[i].f14 = Cl<int>(s->b[i].f14, 0, 99999);
                Layout_PlayMotion(s->lay[i], 4, 1, 0);
                func_088560B4(s->lay[i], s->b[i].f14, 0x1090016);
                s->b[i].f14 = -1;
            }
        }
        Layout_Update(s->lay[i]);
    }
}
}
