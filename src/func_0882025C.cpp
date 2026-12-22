struct __attribute__((aligned(16))) V { float x, y, z; };
struct __attribute__((aligned(16))) M { int m[12]; V pos; };
struct Actor;
extern "C" { V *Actor_BackupPos(Actor *); M func_08820388(Actor *); }
extern "C" void func_0882025C(Actor *a, V *out)
{
    V *p = Actor_BackupPos(a);
    if (p) {
        *out = *p;
    }
    V v;
    M t;
    t = func_08820388(a);
    V *pv = &v;
    float x = t.pos.x, y = t.pos.y, z = t.pos.z;
    v.x = x;
    v.y = y;
    v.z = z;
    *out = v;
}
