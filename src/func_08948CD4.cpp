struct V3 { float x, y, z; };
struct B { char p[4]; char *name; char p8[0xD5 - 8]; signed char flags; };
struct O { char p[0x30]; V3 pos; };
struct A { char p[0x23E]; short id; };
extern "C" int func_0894D8E0(short);
extern "C" void func_0894893C(A *, int, float, float, float);
extern "C" unsigned short func_089560B4(char *);
extern "C" V3 *func_08998788(V3 *, float, float, float);
extern "C" V3 *func_08940A28(V3 *, V3 *);
extern "C" int func_08948CD4(A *a, B *b, O *o)
{
    if (b->flags & 1) func_0894893C(a, func_0894D8E0(a->id), o->pos.x, o->pos.y, o->pos.z);
    if (func_089560B4(b->name) == 0xC) {
        V3 r, t;
        float x = o->pos.x, y = o->pos.y, z = o->pos.z;
        func_08998788(&t, x, y, z);
        func_08940A28(&r, &t);
        o->pos.x = r.x;
        o->pos.y = r.y;
        o->pos.z = r.z;
    }
    return 1;
}
