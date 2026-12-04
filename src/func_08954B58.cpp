extern "C" {

typedef struct Vec3 {
    float x, y, z;
} Vec3;
typedef struct Ent28 {
    Vec3 v0;
    Vec3 v1;
    float f18;
} Ent28;
typedef struct SubD8 {
    char pad0[0xC];
    Ent28 arr[8];
    unsigned char count;
} SubD8;
typedef struct Obj54 {
    char pad0[0xD8];
    SubD8 *fD8;
} Obj54;
void func_08954B58(Obj54 *o, Vec3 *a, Vec3 *b, float f) {
    if (o->fD8->count < 8) {
        Ent28 *e = &o->fD8->arr[o->fD8->count];
        e->v0 = *a;
        e->v1 = *b;
        e->f18 = f;
        o->fD8->count++;
    }
}

}
