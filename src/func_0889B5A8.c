typedef struct { float x, y, z, w; } Vec;
typedef struct { char pad[0x50]; char layout[0x110]; int count; } Obj;
extern char D_089B8F94[1];
extern void func_088B7218(void *, char *, Vec *);
void func_0889B5A8(Obj *o)
{
    Vec v;
    int *n = &o->count;
    float y = *n * 21.0f;
    v.x = 0.0f;
    v.y = y;
    func_088B7218(o->layout, D_089B8F94, &v);
}
