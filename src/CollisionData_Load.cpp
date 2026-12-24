#include "game/funcs.h"
struct Hp { int f0, f4, f8; unsigned char bC, bD; char p[2]; int f10; int f14; void *vt; Hp(); ~Hp(); };
struct A { int f0; int n; char *p; };
struct B { int n; char *p; };
struct H { int groupCount; int cellCount; int triCount; int vertCount; A *groups; B *cells; char *tris; char *verts; char *normals; char pad24[0x30 - 0x24]; char data[1]; };
extern "C" H *CollisionData_Load(void *name, int mode)
{
    Hp hp;
    H *h = (H *)(File_Load(name, mode, 0, -1, 0, 0));
    char *p;
    int i;
    if (h == 0)
        return 0;
    p = h->data;
    h->verts = p;
    p += h->vertCount * 16;
    h->normals = p;
    p += h->triCount * 16;
    h->groups = (A *)p;
    p += h->groupCount * 12;
    h->cells = (B *)p;
    p += h->cellCount * 8;
    for (i = 0; i < h->groupCount; i++) {
        h->groups[i].p = p;
        p += h->groups[i].n * 4;
    }
    for (i = 0; i < h->cellCount; i++) {
        h->cells[i].p = p;
        p += h->cells[i].n * 4;
    }
    h->tris = p;
    return h;
}
