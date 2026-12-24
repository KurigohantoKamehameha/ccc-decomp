#include "game/collision.h"
#include "game/collision_data_funcs.h"
#include "game/file_funcs.h"

struct Hp {
    int f0, f4, f8;
    unsigned char bC, bD;
    char p[2];
    int f10;
    int f14;
    void *vt;
    Hp();
    ~Hp();
};

struct A {
    int f0;
    int n;
    char *p;
};

struct B {
    int n;
    char *p;
};

CollisionMesh *CollisionData_Load(const void *name, int mode)
{
    Hp hp;
    CollisionMesh *h = (CollisionMesh *)(File_Load((const char *)name, mode, 0, -1, 0, 0));
    char *p;
    int i;
    if (h == 0)
        return 0;
    p = (char *)(h + 1);
    h->vertices = (Vec3WA *)p;
    p += h->vertexCount * 16;
    h->normals = (Vec3WA *)p;
    p += h->triCount * 16;
    h->groups = (A *)p;
    p += h->groupCount * 12;
    h->cells = (B *)p;
    p += h->cellCount * 8;
    for (i = 0; i < h->groupCount; i++) {
        ((A *)h->groups)[i].p = p;
        p += ((A *)h->groups)[i].n * 4;
    }
    for (i = 0; i < h->cellCount; i++) {
        ((B *)h->cells)[i].p = p;
        p += ((B *)h->cells)[i].n * 4;
    }
    h->triangles = p;
    return h;
}
