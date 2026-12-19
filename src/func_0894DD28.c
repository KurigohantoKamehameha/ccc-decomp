typedef struct V3 { float x, y, z; } V3;
typedef struct Key { unsigned short t; char pad[0xE]; float f; } Key;
typedef struct Trail { char pad[8]; void *keys; char padC[0xC8 - 0xC]; float limit; } Trail;
typedef struct Cam { char pad[0x38C]; float shift; } Cam;
extern Cam D_08AF08FC;
extern float D_08A1F750;
void func_0894DC30(V3 *, V3 *);
void Vfpu_Vec3Sub(V3 *, V3 *, V3 *);
void Vfpu_Vec3Scale(V3 *, V3 *, float);
void Vfpu_Vec3Add(V3 *, V3 *, V3 *);
Key *func_089441FC(void *, int, int);
int func_0894DD28(V3 *out, int n, Trail *tr, V3 *from, V3 *to)
{
    V3 d;
    V3 s;
    float x;
    float k;
    int i;
    Key *key;
    func_0894DC30(to, from);
    Vfpu_Vec3Sub(&d, to, from);
    x = from->x;
    if (x < 240.0f) {
        k = D_08A1F750 * 0.5f * (x * 2.0f / 480.0f);
    } else if (x > 240.0f) {
        k = -(D_08A1F750 * 0.5f * (480.0f / x * 2.0f));
    } else {
        k = 0.0f;
    }
    D_08AF08FC.shift = k;
    for (i = 0; i < n; i++) {
        key = func_089441FC(tr->keys, 0x20, i);
        Vfpu_Vec3Scale(&s, &d, key->f);
        Vfpu_Vec3Add(&out[i], from, &s);
        if ((float)key->t >= tr->limit)
            return i + 1;
    }
    return 0;
}
