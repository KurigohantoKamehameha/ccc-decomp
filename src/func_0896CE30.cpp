#ifdef __cplusplus
extern "C" {
#endif
typedef struct __attribute__((aligned(16))) Vec4 { float x, y, z, w; } Vec4;
typedef struct __attribute__((aligned(16))) Vec3i { float x, y, z; int w; } Vec3i;
typedef struct Vec3 { float x, y, z; } Vec3;
typedef struct Global {
    char pad0[0x50];
    int f50;
    char pad54[0x2DC];
    Vec3 f330;
    char pad33C[0x80];
    int f3BC;
} Global;
typedef struct FadeRange { float distance; float radius; } FadeRange;
typedef struct Obj {
    char pad0[0xE0];
    void *callback;
    char padE4[0x24];
    Vec3 pos;
    char pad114[0x1C];
    Vec4 color;
} Obj;
extern Global *D_08A27468;
void *Actor_FindByKind(int);
void Actor_GetPos(void *, Vec3i *);
float Vfpu_Sqrtf(float);
int func_088F3584(void *, Vec3 *, float);
void func_0896CA44(void);
int func_0896CE30(Obj *o, void *arg)
{
    FadeRange *range = (FadeRange *)arg;
    Vec4 col;
    Vec3i pos;
    Vec3i tmp;
    Vec4 *pc = &col;
    Vec3i *pt = &tmp;
    void *actor;
    float alpha;
    int ret = 1;
    actor = Actor_FindByKind(D_08A27468->f3BC);
    if (actor) {
        Actor_GetPos(actor, &pos);
    } else {
        tmp.x = D_08A27468->f330.x;
        tmp.y = D_08A27468->f330.y;
        tmp.z = D_08A27468->f330.z;
        pos = tmp;
    }
    pos.x -= o->pos.x;
    pos.y -= o->pos.y;
    pos.z -= o->pos.z;
    alpha = (range->distance - Vfpu_Sqrtf(pos.x * pos.x + pos.y * pos.y + pos.z * pos.z)) / 5.0f;
    if (alpha > 1.0f) alpha = 1.0f;
    else if (alpha <= 0.0f) alpha = 0.0f;
    col.x = 1.0f;
    col.y = 1.0f;
    col.z = 1.0f;
    col.w = alpha;
    o->color = col;
    if (alpha == 0.0f || !func_088F3584(&D_08A27468->f50, &o->pos, range->radius)) {
        o->callback = (void *)func_0896CA44;
        ret = 0;
    } else {
        o->callback = 0;
    }
    return ret;
}
#ifdef __cplusplus
}
#endif
